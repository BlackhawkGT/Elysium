#include "game_platform/files/game_data.h"

#include "game_platform/frame_interpolation/frame_interpolation.h"
#include "game_platform/game_objects.h"
#include "game_platform/game_prefix.h"
#include "game_platform/sound/game_sound.h"
#include "game_platform/sound/sound_loading.h"
#include "platform/data_folder.h"
#include "platform/disc_container.h"
#include "platform/file_writing.h"
#include "platform/memory_card_image.h"
#include "platform/ps1_numbers.h"
#include "platform/settings.h"
#include "renderer/game_renderer.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <array>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <deque>
#include <fstream>
#include <map>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <system_error>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
extern "C" {
#include "game_globals.h"
#include "game_macros.h"
#include "main_disc_buffers.h"
#include "main_disc_image_header.h"

uint8_t g_englishVoices;
}

namespace game_data {
namespace {

const DataFolder* g_discs[2] = {};
Language g_text = Language::kEnglish, g_voices = Language::kEnglish, g_maps = Language::kEnglish;
bool g_languages_used = false;
GameRenderer* g_renderer = nullptr;
std::filesystem::path g_saves;

const DataFolder* disc_of(Language language)
{
    return g_discs[int(language)];
}

// A part of a file, `size` bytes from its sector `sector`, as the PS1 reads SUBMAP.BIN and SUBSCN.BIN
// (US program file 0x8001B38C). The other files are read whole.
struct Part {
    uint32_t sector = 0;
    uint32_t size = UINT32_MAX;
    bool operator==(const Part&) const = default;
};
constexpr Part kWholeFile;

// The chunks besides sound banks that come from the maps' disc, the world's images with writing on them and the
// maps of Yosyonke's gallery and Elysium's Master's room.
struct ChunkFrom {
    const char* path;
    bool map;  // else the image or palette at x, y
    int x, y;
};
constexpr ChunkFrom kChunksFrom[] = {
    {"DAT/ST04T.BIN", false, 384, 256},   {"DAT/ST39T.BIN", false, 384, 256}, {"DAT/ST3901T.BIN", false, 384, 256},
    {"DAT/ST3A02.BIN", false, 384, 256},  {"DAT/ST46T.BIN", false, 384, 256}, {"DAT/ST0AT.BIN", false, 384, 256},
    {"DAT/ST0BT.BIN", false, 512, 256},   {"DAT/ST0BT.BIN", false, 80, 498},  {"DAT/ST0B.BIN", true, 0, 0},
    {"DAT/ST56.BIN", true, 0, 0},         {"DAT/ST32T.BIN", false, 320, 256}, {"DAT/ST32T.BIN", false, 48, 248},
    {"DAT/ST32T.BIN", false, 384, 256},  {"DAT/ST32T.BIN", false, 32, 249},
};

bool has_chunks_from_others(const std::string& path)
{
    for (const ChunkFrom& from : kChunksFrom) {
        if (path == from.path) {
            return true;
        }
    }
    return false;
}

// The game's files, read and unpacked on a thread of their own so that loading a stage doesn't wait for a hard disk
class FileCache {
public:
    enum class Keeps { kNothing, kEverything, kTaken };

    ~FileCache() { stop(); }

    Keeps keeps() const { return keeps_; }

    void start(const DataFolder* data, Keeps keeps)
    {
        stop();
        files_.clear();
        wanted_.clear();
        names_.clear();
        asked_.clear();
        answers_.clear();
        next_ = 0;
        data_.reset();
        if (data) {
            data_ = *data;
        }
        keeps_ = data ? keeps : Keeps::kNothing;
        if (keeps_ == Keeps::kNothing) {
            return;
        }
        for (const DataFolder::File& file : data->files()) {
            const bool container = file.path.rfind("COMMON/", 0) == 0 || file.path.rfind("DAT/", 0) == 0;
            if (container && file.kind == DataFolder::Kind::Ordinary && file.path != "COMMON/STAFF.BIN") {
                wanted_.push_back(file.path);
            }
        }
        names_.insert(wanted_.begin(), wanted_.end());
        stopping_ = false;
        thread_ = std::thread([this] { run(); });
    }

    // A file's chunks from the cache, or read by the thread next while this waits, into `read_now` when the cache
    // doesn't keep them
    const std::vector<disc_container::Chunk>* get(const std::string& path, bool whole,
                                                  std::vector<disc_container::Chunk>& read_now)
    {
        const bool kept = !whole || keeps_ == Keeps::kEverything ||
                          (keeps_ == Keeps::kTaken && has_chunks_from_others(path));
        if (kept) {
            if (const std::vector<disc_container::Chunk>* cached = find(path)) {
                return cached;
            }
        }
        if (!data_) {
            return nullptr;
        }
        const bool keep = kept && names_.count(path) != 0;
        std::unique_lock lock(mutex_);
        asked_.push_back({path, keep});
        wake_.notify_all();
        answered_.wait(lock, [&] { return answers_.count(path) != 0; });
        Answer answer = std::move(answers_.extract(path).mapped());
        if (!answer.read) {
            return nullptr;
        }
        if (keep) {
            return &files_.find(path)->second;
        }
        read_now = std::move(answer.chunks);
        return &read_now;
    }

private:
    // The file's chunks once they are in, which then never change
    const std::vector<disc_container::Chunk>* find(const std::string& path)
    {
        std::lock_guard lock(mutex_);
        const auto found = files_.find(path);
        return found != files_.end() ? &found->second : nullptr;
    }

    struct Ask {
        std::string path;
        bool keep;  // in the cache, else handed to the one who asked
    };
    struct Answer {
        bool read;
        std::vector<disc_container::Chunk> chunks;
    };

    void run()
    {
        std::unique_lock lock(mutex_);
        for (;;) {
            wake_.wait(lock, [this] { return stopping_ || !asked_.empty() || next_ < wanted_.size(); });
            if (stopping_) {
                return;
            }
            const bool asked = !asked_.empty();
            Ask ask{};
            if (asked) {
                ask = std::move(asked_.front());
                asked_.pop_front();
            } else {
                ask = {wanted_[next_++], true};
            }
            if (ask.keep && files_.count(ask.path)) {
                if (asked) {
                    answers_.emplace(ask.path, Answer{true, {}});
                    answered_.notify_all();
                }
                continue;
            }
            lock.unlock();
            std::vector<uint8_t> bytes;
            std::vector<disc_container::Chunk> chunks;
            std::string error;
            const bool read = data_->read_file(ask.path, bytes) && disc_container::read_chunks(bytes, chunks, error);
            if (!read && asked) {
                SDL_Log("The game's file %s can't be read: %s", ask.path.c_str(), error.c_str());
            }
            if (read && ask.keep && keeps_ == Keeps::kTaken && !has_chunks_from_others(ask.path)) {
                std::erase_if(chunks, [](const disc_container::Chunk& chunk) {
                    return chunk.type != disc_container::kSoundBank5;
                });
            }
            lock.lock();
            if (read && ask.keep) {
                files_.emplace(ask.path, std::move(chunks));
                chunks.clear();
            }
            if (asked) {
                answers_.emplace(ask.path, Answer{read, std::move(chunks)});
                answered_.notify_all();
            }
        }
    }

    void stop()
    {
        {
            std::lock_guard lock(mutex_);
            stopping_ = true;
        }
        wake_.notify_all();
        if (thread_.joinable()) {
            thread_.join();
        }
    }

    std::thread thread_;
    std::mutex mutex_;
    std::condition_variable wake_, answered_;
    bool stopping_ = false;
    std::optional<DataFolder> data_;  // a copy, so the thread never reads a disc the program has closed
    std::vector<std::string> wanted_;  // the files the thread reads on its own, in order
    size_t next_ = 0;
    std::unordered_set<std::string> names_;  // wanted_ as a set
    std::deque<Ask> asked_;
    std::unordered_map<std::string, Answer> answers_;
    std::unordered_map<std::string, std::vector<disc_container::Chunk>> files_;
    Keeps keeps_ = Keeps::kNothing;
};

FileCache g_caches[2];

// A file's chunks from a language's disc, into `read_now` when the cache doesn't keep them
const std::vector<disc_container::Chunk>* chunks_of(Language language, const std::string& path, bool whole,
                                                   std::vector<disc_container::Chunk>& read_now)
{
    return g_caches[int(language)].get(path, whole, read_now);
}

// A file's chunks with its sound banks from the other version, when it has as many going to the same places
bool take_sound_banks(const std::vector<disc_container::Chunk>& chunks, const std::vector<disc_container::Chunk>& other,
                      std::vector<disc_container::Chunk>& mixed)
{
    std::vector<const disc_container::Chunk*> banks;
    for (const disc_container::Chunk& chunk : other) {
        if (chunk.type == disc_container::kSoundBank5) {
            banks.push_back(&chunk);
        }
    }
    size_t next = 0;
    for (const disc_container::Chunk& chunk : chunks) {
        if (chunk.type == disc_container::kSoundBank5 &&
            (next == banks.size() || banks[next++]->destination != chunk.destination)) {
            return false;
        }
    }
    if (next != banks.size() || banks.empty()) {
        return false;
    }
    mixed = chunks;
    next = 0;
    for (disc_container::Chunk& chunk : mixed) {
        if (chunk.type == disc_container::kSoundBank5) {
            chunk = *banks[next++];
        }
    }
    return true;
}

// The chunks that start in a part of a file
std::vector<const disc_container::Chunk*> in_part(const std::vector<disc_container::Chunk>& chunks, const Part& part)
{
    const uint64_t start = uint64_t(part.sector) * disc_container::kSectorSize;
    std::vector<const disc_container::Chunk*> kept;
    for (const disc_container::Chunk& chunk : chunks) {
        if (chunk.offset >= start && chunk.offset - start < part.size) {
            kept.push_back(&chunk);
        }
    }
    return kept;
}

bool is_image(const disc_container::Chunk& chunk)
{
    return chunk.type == disc_container::kImage || chunk.type == disc_container::kCompressedImage;
}

bool is_message(const disc_container::Chunk& chunk)
{
    return chunk.type == disc_container::kMessageText || chunk.type == disc_container::kCompressed20;
}

std::array<PixelRect, 2> image_rects(const disc_container::Chunk& chunk);

// Whether a chunk is one of kChunksFrom
bool from_others(const std::string& path, const disc_container::Chunk& chunk)
{
    for (const ChunkFrom& from : kChunksFrom) {
        if (path != from.path) {
            continue;
        }
        bool found = false;
        if (from.map) {
            found = chunk.type == disc_container::kStoredData11 || chunk.type == disc_container::kCompressed13;
        } else if (is_image(chunk)) {
            for (const PixelRect& rect : image_rects(chunk)) {
                found = found || (rect.width > 0 && rect.height > 0 && rect.x == from.x && rect.y == from.y);
            }
        }
        if (found) {
            return true;
        }
    }
    return false;
}

// The disc a chunk of one of the game's files comes from
Language language_of(const std::string& path, const disc_container::Chunk& chunk)
{
    return from_others(path, chunk) ? g_maps : g_text;
}

// A file's chunks from the text's disc, with the other disc's taken from its version when the chunks match
const std::vector<disc_container::Chunk>* with_chunks_from_others(const std::string& path,
                                                                 const std::vector<disc_container::Chunk>* chunks,
                                                                 std::vector<disc_container::Chunk>& mixed)
{
    const Language other = g_text == Language::kEnglish ? Language::kJapanese : Language::kEnglish;
    if (!has_chunks_from_others(path) || !disc_of(other) || g_maps != other) {
        return chunks;
    }
    std::vector<disc_container::Chunk> read_now;
    const std::vector<disc_container::Chunk>* theirs = chunks_of(other, path, true, read_now);
    if (!theirs || theirs->size() != chunks->size()) {
        return chunks;
    }
    for (size_t i = 0; i < chunks->size(); ++i) {
        if ((*theirs)[i].type != (*chunks)[i].type) {
            return chunks;
        }
    }
    std::vector<disc_container::Chunk> taken;
    for (size_t i = 0; i < chunks->size(); ++i) {
        if (language_of(path, (*chunks)[i]) == other) {
            if (taken.empty()) {
                taken = *chunks;
            }
            taken[i] = (*theirs)[i];
        }
    }
    if (taken.empty()) {
        return chunks;
    }
    mixed = std::move(taken);
    return &mixed;
}

std::array<PixelRect, 2> image_rects(const disc_container::Chunk& chunk)
{
    const disc_container::ImageHeader header = disc_container::read_image_header(chunk.header);
    auto rect = [](const disc_container::ImageRect& r) { return PixelRect{r.x, r.y, r.width, r.height}; };
    return {rect(header.palette), rect(header.image)};
}

// The last load of each file part, in order, and the video memory its images wrote, to redo them after a disc change
struct Load {
    unsigned number;
    Part part;
    uint64_t order;
};
struct Upload {
    unsigned number;
    Part part;
    uint64_t order;
    PixelRect rect;
};
std::vector<Load> g_loads;
std::vector<Upload> g_uploads;
uint64_t g_load_order = 0;

void note_uploads(unsigned number, const Part& part, uint64_t order,
                  const std::vector<const disc_container::Chunk*>& chunks)
{
    std::erase_if(g_uploads, [&](const Upload& upload) { return upload.number == number && upload.part == part; });
    for (const disc_container::Chunk* chunk : chunks) {
        if (is_image(*chunk)) {
            for (const PixelRect& rect : image_rects(*chunk)) {
                if (rect.width > 0 && rect.height > 0) {
                    g_uploads.push_back({number, part, order, rect});
                }
            }
        }
    }
}

void note_load(unsigned number, const Part& part, const std::vector<const disc_container::Chunk*>& chunks)
{
    std::erase_if(g_loads, [&](const Load& load) { return load.number == number && load.part == part; });
    g_loads.push_back({number, part, ++g_load_order});
    note_uploads(number, part, g_load_order, chunks);
}

// The video memory the loads after `order` wrote
std::vector<PixelRect> written_after(uint64_t order)
{
    std::vector<PixelRect> rects;
    for (const Upload& upload : g_uploads) {
        if (upload.order > order) {
            rects.push_back(upload.rect);
        }
    }
    return rects;
}

// The parts of a rectangle that none of `over` covers, as rectangles, with equal spans in following rows joined
std::vector<PixelRect> uncovered(const PixelRect& rect, const std::vector<PixelRect>& over)
{
    std::vector<PixelRect> parts;
    std::vector<std::pair<int, int>> spans_before;
    size_t first_open = 0;
    for (int y = rect.y; y < rect.y + rect.height; ++y) {
        std::vector<std::pair<int, int>> spans = {{rect.x, rect.x + rect.width}};
        for (const PixelRect& o : over) {
            if (y < o.y || y >= o.y + o.height) {
                continue;
            }
            std::vector<std::pair<int, int>> left;
            for (const auto& [from, to] : spans) {
                if (o.x >= to || o.x + o.width <= from) {
                    left.push_back({from, to});
                    continue;
                }
                if (from < o.x) {
                    left.push_back({from, o.x});
                }
                if (o.x + o.width < to) {
                    left.push_back({o.x + o.width, to});
                }
            }
            spans = std::move(left);
        }
        if (y > rect.y && spans == spans_before) {
            for (size_t i = first_open; i < parts.size(); ++i) {
                ++parts[i].height;
            }
            continue;
        }
        first_open = parts.size();
        for (const auto& [from, to] : spans) {
            parts.push_back({from, y, to - from, 1});
        }
        spans_before = std::move(spans);
    }
    return parts;
}

// The game's two buffers of model data and of map data, the second of each first
uint8_t* const kModelBuffers[2] = {reinterpret_cast<uint8_t*>(MAIN_DISC_MODEL_BUFFER_1),
                                   reinterpret_cast<uint8_t*>(MAIN_DISC_MODEL_BUFFER_0)};
uint8_t* const kMapBuffers[2] = {g_mapFileBuffer1, g_mapFileBuffer0};

void report_once(unsigned what, const char* format)
{
    static std::set<unsigned> reported;
    if (reported.insert(what).second) {
        SDL_Log(format, what);
    }
}

// The file for one of the game's file numbers, which are the files' places on the disc
const DataFolder::File* file_for_number(unsigned number)
{
    const auto& files = text_disc().files();
    if (number >= files.size()) {
        report_once(number, "The game asked for its file %u, which doesn't exist");
        return nullptr;
    }
    return &files[number];
}

// The PS1 picks the buffer the game's index says, the other one when the chunk's own select byte is set
uint8_t* double_buffer(uint8_t* const (&buffers)[2], uint8_t index, uint8_t select)
{
    return buffers[(select != 0) != (index != 0) ? 1 : 0];
}

void copy_to(uint8_t* place, const disc_container::Chunk& chunk)
{
    const size_t offset = size_t(place - g_fileMemory);
    if (place < g_fileMemory || offset + chunk.data.size() > FILE_MEMORY_SIZE) {
        SDL_Log("A type %u chunk doesn't fit in the game's file memory", chunk.type);
        return;
    }
    std::memcpy(place, chunk.data.data(), chunk.data.size());
}

// A chunk the PS1 loader puts at the address in its header
void copy_to_address(uint32_t address, const disc_container::Chunk& chunk)
{
    if (address < FILE_MEMORY_START || address - FILE_MEMORY_START + chunk.data.size() > FILE_MEMORY_SIZE) {
        SDL_Log("A type %u chunk doesn't fit at 0x%08X", chunk.type, address);
        return;
    }
    copy_to(reinterpret_cast<uint8_t*>(FILE_MEMORY(address)), chunk);
}

// Whether a chunk is a piece of the game's code, which the C source has, and not one of MegaMan's models
bool is_code(const disc_container::Chunk& chunk)
{
    constexpr uint32_t kModels = 0x80110000, kSubScreen = 0x801D6800;
    return chunk.type == disc_container::kProgramCode &&
           (chunk.destination < kModels || chunk.destination == kSubScreen);
}

void place(const disc_container::Chunk& chunk)
{
    const uint8_t* header = chunk.header.data();
    const uint32_t destination = chunk.destination;
    switch (chunk.type) {
    case disc_container::kProgramCode:
        if (!is_code(chunk)) {
            copy_to_address(destination, chunk);
        }
        break;
    case disc_container::kImage:
    case disc_container::kCompressedImage:
        upload_image(chunk);
        break;
    case disc_container::kCompressed4:
        copy_to_address(destination, chunk);
        break;
    case disc_container::kStoredData10:
        copy_to(double_buffer(kModelBuffers, g_modelBufferIndex, header[disc_container::kStoredBufferAt]) + destination, chunk);
        frame_interpolation::model_data_loaded();
        break;
    case disc_container::kStoredData11:
        copy_to(double_buffer(kMapBuffers, g_mapBufferIndex, header[disc_container::kStoredBufferAt]) + destination, chunk);
        frame_interpolation::map_data_loaded();
        break;
    case disc_container::kCompressed12:
        copy_to(double_buffer(kModelBuffers, g_modelBufferIndex, header[disc_container::kCompressedBufferAt]) + destination, chunk);
        frame_interpolation::model_data_loaded();
        break;
    case disc_container::kCompressed13:
        copy_to(double_buffer(kMapBuffers, g_mapBufferIndex, header[disc_container::kCompressedBufferAt]) + destination, chunk);
        frame_interpolation::map_data_loaded();
        break;
    case disc_container::kMessageText:
    case disc_container::kCompressed20:
        copy_to(g_loadedMessages, chunk);
        break;
    case disc_container::kCompressed19:
        break;  // the PS1's loader does nothing with it
    case disc_container::kSoundBank5:
    case disc_container::kSoundBank14:
    case disc_container::kStoredMusic8:
    case disc_container::kCompressedMusic9:
    case disc_container::kStoredMusic15:
    case disc_container::kCompressedMusic:
        LoadSoundPart(chunk.type, chunk.header.data(), chunk.data.data(), uint32_t(chunk.data.size()));
        break;
    default:
        report_once(chunk.type, "The game's loader doesn't handle chunks of type %u yet");
        break;
    }
}

// Named by the number the save lists show, save1.dat for the first save
std::filesystem::path save_file(int slot)
{
    char name[32];
    std::snprintf(name, sizeof(name), "save%d.dat", slot + 1);
    return g_saves / name;
}

// The number in a file's name between `prefix` and `suffix` (either in any case), or -1
int number_in_name(const std::string& name, const char* prefix, const char* suffix)
{
    const size_t before = std::strlen(prefix), after = std::strlen(suffix);
    if (name.size() <= before + after || name.size() > before + after + 5 ||
        SDL_strncasecmp(name.c_str(), prefix, before) != 0 ||
        SDL_strcasecmp(name.c_str() + name.size() - after, suffix) != 0) {
        return -1;
    }
    int number = 0;
    for (size_t i = before; i < name.size() - after; ++i) {
        if (name[i] < '0' || name[i] > '9') {
            return -1;
        }
        number = number * 10 + (name[i] - '0');
    }
    return number;
}

int save_file_slot(const std::string& name)
{
    const int number = number_in_name(name, "save", ".dat");
    return number > 0 ? number - 1 : -1;
}

// As the game's last scan found them
std::set<int> g_used_slots;

using SaveSlots = memory_card_image::Saves;

// Memory cards in the saves folder work as saves too, and the first by name wins if two use the same slot
SaveSlots card_saves()
{
    std::vector<std::filesystem::path> files;
    std::error_code error;
    for (std::filesystem::directory_iterator item(g_saves, error), end; !error && item != end; item.increment(error)) {
        files.push_back(item->path());
    }
    std::sort(files.begin(), files.end());
    SaveSlots saves;
    for (const std::filesystem::path& file : files) {
        saves.merge(memory_card_image::read(file));
    }
    return saves;
}

// The save files, and a memory card's save for a slot without one
SaveSlots read_saves()
{
    std::set<int> files;
    std::error_code error;
    for (std::filesystem::directory_iterator item(g_saves, error), end; !error && item != end; item.increment(error)) {
        const int slot = save_file_slot(item->path().filename().string());
        std::error_code type_error;
        if (slot >= 0 && item->is_regular_file(type_error)) {
            files.insert(slot);
        }
    }
    SaveSlots saves = card_saves();
    for (const int slot : files) {
        std::ifstream file(save_file(slot), std::ios::binary);
        std::vector<char> save(memory_card_image::kSaveSize);
        file.read(save.data(), std::streamsize(save.size()));
        save.resize(size_t(file.gcount()));
        if (!save.empty() || !saves.count(slot)) {
            saves[slot] = std::move(save);
        }
    }
    return saves;
}

bool write_save_file(int slot, const std::vector<char>& save)
{
    std::error_code error;
    std::filesystem::create_directories(g_saves, error);
    std::string problem;
    if (!write_whole_file(save_file(slot), {save.data(), save.size()}, problem)) {
        SDL_Log("The save %s", problem.c_str());
        return false;
    }
    return true;
}

CardResult take_in_card(const std::filesystem::path& card, SaveSlots& saves)
{
    CardResult result = CardResult::kNothingNew;
    for (const auto& [slot_on_card, save] : memory_card_image::read(card)) {
        if (std::any_of(saves.begin(), saves.end(), [&](const auto& had) { return had.second == save; })) {
            continue;
        }
        int slot = slot_on_card;
        while (saves.count(slot)) {
            ++slot;
        }
        if (!write_save_file(slot, save)) {
            return CardResult::kFailed;
        }
        saves[slot] = save;
        result = CardResult::kDone;
    }
    return result;
}

CardResult write_card(std::filesystem::path card, const std::vector<std::vector<char>>& saves, bool japanese)
{
    // SDL's save window doesn't add .mcd to a typed name, so add it unless that file already exists
    std::error_code error;
    if (std::filesystem::path named = card; !card.has_extension() && !std::filesystem::exists(named += ".mcd", error)) {
        card = named;
    }
    const std::vector<char> image = memory_card_image::make(saves, japanese);
    std::string problem;
    if (!write_whole_file(card, {image.data(), image.size()}, problem)) {
        SDL_Log("The memory card file %s", problem.c_str());
        return CardResult::kFailed;
    }
    return CardResult::kDone;
}

// The saves folder, read and written on a thread of its own so the game never waits for a hard disk to spin up
class SaveFolder {
public:
    ~SaveFolder()
    {
        if (!thread_.joinable()) {
            return;
        }
        SDL_RemoveEventWatch(look_on_focus, this);
        {
            std::lock_guard lock(mutex_);
            stopping_ = true;
        }
        wake_.notify_one();
        thread_.join();
    }

    void start()
    {
        look_ = true;
        thread_ = std::thread([this] { run(); });
        SDL_AddEventWatch(look_on_focus, this);
    }

    void look_again()
    {
        {
            std::lock_guard lock(mutex_);
            look_ = true;
        }
        wake_.notify_one();
    }

    // The save slots that have a save, as the latest look and the saves written since show them, after the first look
    std::set<int> slots()
    {
        std::unique_lock lock(mutex_);
        looked_.wait(lock, [this] { return looked_once_; });
        std::set<int> slots;
        for (const auto& found : found_) {
            slots.insert(found.first);
        }
        return slots;
    }

    // Copies up to `size` bytes of a save, the waiting one if there is one, and gives false when the slot has none
    bool read(int slot, char* buffer, uint32_t size)
    {
        std::unique_lock lock(mutex_);
        looked_.wait(lock, [this] { return looked_once_; });
        const std::vector<char>* save = nullptr;
        for (const Write& write : writes_) {
            if (write.slot == slot) {
                save = &write.save;
            }
        }
        if (!save) {
            const auto found = found_.find(slot);
            save = found != found_.end() ? &found->second : nullptr;
        }
        if (!save || save->empty()) {
            return false;
        }
        std::memcpy(buffer, save->data(), std::min<size_t>(size, save->size()));
        return true;
    }

    void write(int slot, const char* data, uint32_t size)
    {
        {
            std::lock_guard lock(mutex_);
            writes_.push_back({slot, std::vector<char>(data, data + size)});
        }
        wake_.notify_one();
    }

    void use_card(const std::filesystem::path& card, std::vector<int> slots, bool japanese)
    {
        {
            std::lock_guard lock(mutex_);
            card_ = {card, std::move(slots), japanese};
            card_result_ = CardResult::kUnderWay;
        }
        wake_.notify_one();
    }

    CardResult last_card_result()
    {
        std::lock_guard lock(mutex_);
        return card_result_;
    }

    WriteResult last_write_result()
    {
        std::lock_guard lock(mutex_);
        return !writes_.empty() ? WriteResult::kUnderWay : last_written_ ? WriteResult::kWritten : WriteResult::kFailed;
    }

private:
    struct Write {
        int slot;
        std::vector<char> save;
    };
    struct Card {
        std::filesystem::path path;
        std::vector<int> slots;  // empty for an import
        bool japanese;
    };

    // The window getting the focus back may mean the player changed the folder in another program
    static bool SDLCALL look_on_focus(void* folder, SDL_Event* event)
    {
        if (event->type == SDL_EVENT_WINDOW_FOCUS_GAINED) {
            static_cast<SaveFolder*>(folder)->look_again();
        }
        return true;
    }

    // The saves waiting are written before the next look, and all of them before the thread ends
    void run()
    {
        std::unique_lock lock(mutex_);
        for (;;) {
            wake_.wait(lock, [this] { return !writes_.empty() || card_ || look_ || stopping_; });
            if (!writes_.empty()) {
                const Write write = writes_.front();
                lock.unlock();
                const bool written = write_save_file(write.slot, write.save);
                lock.lock();
                writes_.pop_front();
                last_written_ = written;
                if (written) {
                    found_[write.slot] = write.save;
                }
            } else if (card_) {
                const Card card = *std::exchange(card_, std::nullopt);
                SaveSlots saves = found_;
                lock.unlock();
                CardResult result;
                if (card.slots.empty()) {
                    result = take_in_card(card.path, saves);
                } else {
                    std::vector<std::vector<char>> chosen;
                    for (const int slot : card.slots) {
                        chosen.push_back(saves[slot]);
                    }
                    result = write_card(card.path, chosen, card.japanese);
                }
                lock.lock();
                found_ = std::move(saves);
                card_result_ = result;
            } else if (stopping_) {
                return;
            } else {
                look_ = false;
                lock.unlock();
                SaveSlots found = read_saves();
                lock.lock();
                found_ = std::move(found);
                looked_once_ = true;
                looked_.notify_all();
            }
        }
    }

    std::thread thread_;
    std::mutex mutex_;
    std::condition_variable wake_, looked_;
    std::deque<Write> writes_;  // each until its file is written
    SaveSlots found_;
    std::optional<Card> card_;
    CardResult card_result_ = CardResult::kDone;
    bool look_ = false, looked_once_ = false, last_written_ = true, stopping_ = false;
};

SaveFolder g_save_folder;

}  // namespace

void upload_image(const disc_container::Chunk& chunk, const std::vector<PixelRect>& keep)
{
    const auto [palette, image] = image_rects(chunk);
    const size_t palette_bytes = size_t(palette.width) * palette.height * 2;
    const size_t image_bytes = size_t(image.width) * image.height * 2;
    if (palette_bytes + image_bytes > chunk.data.size()) {
        SDL_Log("An image chunk is shorter than its rectangles");
        return;
    }
    const auto* pixels = reinterpret_cast<const uint16_t*>(chunk.data.data());
    // Where the palette goes (the PS1's BeginDirectDiscImageSector). 0 is video memory itself, and 1 and 2 are
    // palettes the game changes, kept in staging rows the frame loads at lines 240 and 496.
    const int staging = disc_container::read_image_header(chunk.header).palette_goes;
    const int row = staging == 1 ? palette.y - 240 : palette.y - 496 + 8;
    const bool staged = (staging == 1 || staging == 2) && palette.x + palette.width <= 256 && row >= 0 &&
                        row + palette.height <= 16;
    // A part of a rectangle, from its pixels
    std::vector<uint16_t> piece;
    const auto take = [&](const PixelRect& whole, const uint16_t* from, const PixelRect& part) {
        piece.resize(size_t(part.width) * part.height);
        for (int y = 0; y < part.height; ++y) {
            std::memcpy(piece.data() + size_t(y) * part.width,
                        from + size_t(part.y - whole.y + y) * whole.width + (part.x - whole.x), size_t(part.width) * 2);
        }
        return piece.data();
    };
    const std::vector<PixelRect> palette_parts =
        palette_bytes ? uncovered(palette, keep) : std::vector<PixelRect>{};
    for (const PixelRect& part : palette_parts) {
        const uint16_t* colors = take(palette, pixels, part);
        if (!staged) {
            g_renderer->upload(part, colors);
            continue;
        }
        const int first = part.y - palette.y + row;
        for (int y = 0; y < part.height; ++y) {
            std::memcpy(g_vramStagingRows + (first + y) * 512 + part.x * 2, colors + size_t(y) * part.width,
                        size_t(part.width) * 2);
        }
        g_vramStagingDirtyRows |= ((1u << part.height) - 1) << first;
    }
    if (image_bytes) {
        for (const PixelRect& part : uncovered(image, keep)) {
            g_renderer->upload(part, take(image, pixels + palette_bytes / 2, part));
        }
    }
}

bool video_memory_of(const std::string& path, int x, int y, int width, int height, std::vector<uint16_t>& pixels)
{
    std::vector<disc_container::Chunk> read_now;
    const std::vector<disc_container::Chunk>* chunks = chunks_of(g_text, path, true, read_now);
    if (!chunks) {
        return false;
    }
    for (const disc_container::Chunk& chunk : *chunks) {
        if (chunk.type != disc_container::kImage && chunk.type != disc_container::kCompressedImage) {
            continue;
        }
        size_t start = 0;
        for (const PixelRect& rect : image_rects(chunk)) {
            const int left = rect.x, top = rect.y, w = rect.width, rows = rect.height;
            const size_t bytes = size_t(w) * size_t(rows) * 2;
            if (start + bytes > chunk.data.size()) {
                break;
            }
            if (left <= x && top <= y && left + w >= x + width && top + rows >= y + height) {
                pixels.resize(size_t(width) * size_t(height));
                for (int row = 0; row < height; ++row) {
                    for (int column = 0; column < width; ++column) {
                        const size_t from = start + (size_t(y + row - top) * size_t(w) + size_t(x + column - left)) * 2;
                        pixels[size_t(row) * size_t(width) + size_t(column)] = read_u16(chunk.data.data() + from);
                    }
                }
                return true;
            }
            start += bytes;
        }
    }
    return false;
}

void connect(const Discs& discs, GameRenderer& renderer, const std::filesystem::path& saves)
{
    g_discs[int(Language::kEnglish)] = discs.english;
    g_discs[int(Language::kJapanese)] = discs.japanese;
    g_renderer = &renderer;
    g_saves = saves;
    g_save_folder.start();
}

namespace {

bool overlaps_any(const std::array<PixelRect, 2>& rects, const std::vector<PixelRect>& areas)
{
    for (const PixelRect& a : rects) {
        for (const PixelRect& b : areas) {
            if (a.width > 0 && a.height > 0 && b.width > 0 && b.height > 0 && a.x < b.x + b.width &&
                b.x < a.x + a.width && a.y < b.y + b.height && b.y < a.y + a.height) {
                return true;
            }
        }
    }
    return false;
}

// After a change of the text's disc, each loaded file in the order of its last load puts back its message and image
// chunks that differ, an image only where no later load has written since.
void reload_text(Language before)
{
    for (const Load& load : std::vector<Load>(g_loads)) {
        const DataFolder::File* file = file_for_number(load.number);
        if (!file) {
            continue;
        }
        std::vector<disc_container::Chunk> read_before, read_now;
        const std::vector<disc_container::Chunk>* was = chunks_of(before, file->path, true, read_before);
        const std::vector<disc_container::Chunk>* is = chunks_of(g_text, file->path, true, read_now);
        if (!was || !is) {
            continue;
        }
        const std::vector<const disc_container::Chunk*> old_part = in_part(*was, load.part);
        const std::vector<const disc_container::Chunk*> new_part = in_part(*is, load.part);
        bool same_layout = old_part.size() == new_part.size();
        for (size_t i = 0; same_layout && i < new_part.size(); ++i) {
            same_layout = old_part[i]->type == new_part[i]->type;
        }
        std::vector<PixelRect> put_back;
        for (size_t i = 0; i < new_part.size(); ++i) {
            const disc_container::Chunk& chunk = *new_part[i];
            if ((!is_image(chunk) && !is_message(chunk)) || language_of(file->path, chunk) != g_text) {
                continue;
            }
            const bool same = same_layout && old_part[i]->data == chunk.data && old_part[i]->header == chunk.header;
            if (is_message(chunk)) {
                if (!same) {
                    copy_to(g_loadedMessages, chunk);
                }
                continue;
            }
            const std::array<PixelRect, 2> rects = image_rects(chunk);
            if (same && !overlaps_any(rects, put_back)) {
                continue;
            }
            upload_image(chunk, written_after(load.order));
            put_back.insert(put_back.end(), rects.begin(), rects.end());
        }
        if (!same_layout) {
            note_uploads(load.number, load.part, load.order, new_part);
        }
    }
}

// Puts the world's images with writing in the maps' disc's version after a change, where no later load has written
void reload_maps_and_textures()
{
    for (const Load& load : g_loads) {
        const DataFolder::File* file = file_for_number(load.number);
        if (!file || !has_chunks_from_others(file->path)) {
            continue;
        }
        std::vector<disc_container::Chunk> read_now;
        const std::vector<disc_container::Chunk>* chunks = chunks_of(g_maps, file->path, true, read_now);
        if (!chunks) {
            continue;
        }
        for (const disc_container::Chunk* chunk : in_part(*chunks, load.part)) {
            if (is_image(*chunk) && from_others(file->path, *chunk)) {
                upload_image(*chunk, written_after(load.order));
            }
        }
    }
}

// The game's sound banks from the voices' disc, the latest load's bank in each of the 5 places (g_soundBanks)
void reload_voices()
{
    constexpr size_t kBankPlaces = 5;
    std::set<unsigned> places;
    for (auto load = g_loads.rbegin(); load != g_loads.rend() && places.size() < kBankPlaces; ++load) {
        const DataFolder::File* file = file_for_number(load->number);
        std::vector<disc_container::Chunk> read_now;
        const std::vector<disc_container::Chunk>* chunks =
            file ? chunks_of(g_voices, file->path, false, read_now) : nullptr;
        if (!chunks) {
            continue;
        }
        for (const disc_container::Chunk* chunk : in_part(*chunks, load->part)) {
            if ((chunk->type == disc_container::kSoundBank5 || chunk->type == disc_container::kSoundBank14) &&
                places.insert(SoundBankPlace(chunk->header.data())).second) {
                ReloadSoundBank(chunk->header.data(), chunk->data.data());
            }
        }
    }
}

}  // namespace

void use_languages(Language text, Language voices, Language maps)
{
    const auto imported = [](Language language) {
        return disc_of(language) ? language
                                 : language == Language::kEnglish ? Language::kJapanese : Language::kEnglish;
    };
    const Language text_before = g_text, voices_before = g_voices, maps_before = g_maps;
    g_text = imported(text);
    g_voices = imported(voices);
    g_englishVoices = g_voices == Language::kEnglish ? 1 : 0;
    g_maps = imported(maps);
    for (const Language language : {Language::kEnglish, Language::kJapanese}) {
        FileCache& cache = g_caches[int(language)];
        const FileCache::Keeps keeps = language == g_text ? FileCache::Keeps::kEverything : FileCache::Keeps::kTaken;
        // A whole disc's files serve what is taken from it too
        if (cache.keeps() != keeps &&
            !(cache.keeps() == FileCache::Keeps::kEverything && keeps == FileCache::Keeps::kTaken)) {
            cache.start(disc_of(language), keeps);
        }
    }
    if (g_languages_used && g_text != text_before) {
        reload_text(text_before);
    }
    if (g_languages_used && g_voices != voices_before) {
        reload_voices();
    }
    if (g_languages_used && g_maps != maps_before) {
        reload_maps_and_textures();
    }
    g_languages_used = true;
}

bool imported(Language language)
{
    return disc_of(language) != nullptr;
}

void add_disc(Language language, const DataFolder& disc)
{
    g_discs[int(language)] = &disc;
}

Language text_language()
{
    return g_text;
}

Language voice_language()
{
    return g_voices;
}

Language map_language()
{
    return g_maps;
}

const DataFolder& text_disc()
{
    return *disc_of(g_text);
}

const DataFolder& voice_disc()
{
    return *disc_of(g_voices);
}

namespace {

// Reads one of the game's files, or a part of it, and puts its chunks in place
void load(unsigned number, const Part& part)
{
    const DataFolder::File* file = file_for_number(number);
    if (!file) {
        return;
    }
    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "The game loads its file %u: %s", number, file->path.c_str());
    BeginSoundFileRead();
    std::vector<disc_container::Chunk> read_now;
    const std::vector<disc_container::Chunk>* chunks = chunks_of(g_text, file->path, true, read_now);
    if (!chunks) {
        return;
    }
    std::vector<disc_container::Chunk> mixed, voices_read, taken;
    if (g_voices != g_text) {
        const std::vector<disc_container::Chunk>* other = chunks_of(g_voices, file->path, false, voices_read);
        if (other && take_sound_banks(*chunks, *other, mixed)) {
            chunks = &mixed;
        }
    }
    chunks = with_chunks_from_others(file->path, chunks, taken);
    std::vector<disc_container::Chunk> kept;
    if (!(part == kWholeFile)) {
        for (const disc_container::Chunk* chunk : in_part(*chunks, part)) {
            kept.push_back(*chunk);
        }
        chunks = &kept;
    }
    for (const disc_container::Chunk& chunk : *chunks) {
        // The code of the program's parts, the stages and the special weapons comes with its tables, fresh
        if (is_code(chunk)) {
            PutBackFileTables(file->path.c_str());
        }
        place(chunk);
    }
    note_load(number, part, in_part(*chunks, kWholeFile));
}

}  // namespace

void load_file(unsigned number)
{
    load(number, kWholeFile);
}

void load_file_part(unsigned number, uint32_t sector, uint32_t size)
{
    load(number, {sector, size});
}

void write_save(int slot, const char* data, uint32_t size)
{
    g_save_folder.write(slot, data, size);
}

WriteResult last_write_result()
{
    return g_save_folder.last_write_result();
}

void import_saves(const std::filesystem::path& card)
{
    g_save_folder.use_card(card, {}, false);
}

void export_saves(const std::filesystem::path& card, const std::vector<int>& slots, bool japanese)
{
    g_save_folder.use_card(card, slots, japanese);
}

CardResult last_card_result()
{
    return g_save_folder.last_card_result();
}

}  // namespace game_data

extern "C" {

// As many saves as the folder holds. The thread then looks again for the next time.
void RefreshSaveSlots(void)
{
    game_data::g_used_slots = game_data::g_save_folder.slots();
    game_data::g_save_folder.look_again();
}

int SaveSlotUsed(int slot)
{
    return game_data::g_used_slots.count(slot) ? 1 : 0;
}

int HighestSaveSlot(void)
{
    return game_data::g_used_slots.empty() ? -1 : *game_data::g_used_slots.rbegin();
}

int ReadSaveSlot(int slot, void* buffer, uint32_t size)
{
    return game_data::g_save_folder.read(slot, static_cast<char*>(buffer), size) ? 1 : 0;
}

}  // extern "C"
