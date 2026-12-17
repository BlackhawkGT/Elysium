#include "game_platform/text/text_tables.h"

#include "game_platform/text/disc_text.h"
#include "game_platform/game_frame.h"
#include "game_platform/game_prefix.h"
#include "platform/data_folder.h"
#include "platform/disc_container.h"
#include "platform/ps1_numbers.h"

#include "message_script_encoding.h"

#include <algorithm>
#include <cstring>
#include <map>
#include <utility>

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4201)  // the game's unnamed structs inside unions
#endif
extern "C" {
#include "menu_data.h"
#include "message_flags.h"
}
#ifdef _MSC_VER
#pragma warning(pop)
#endif

extern "C" {
uint8_t g_englishVersion;
}

namespace {

// What each table holds in each version, in g_discTexts' order; empty while that version's disc isn't there
std::vector<std::vector<uint8_t>> g_english, g_japanese;

// Bytes that a file puts into the PS1's memory, from `start` on
struct Memory {
    uint32_t start;
    std::vector<uint8_t> bytes;
};

// What a file puts into memory, a program file after its header (the address at 0x18 says where) or a container's parts
// of code and data
bool read_memory(const DataFolder& data, const char* path, std::vector<Memory>& out, std::string& error)
{
    constexpr size_t kProgramHeader = 0x800;
    std::vector<uint8_t> file;
    if (!data.read_file(path, file)) {
        error = std::string(path) + " can't be read";
        return false;
    }
    if (path == std::string(data.boot_file())) {
        if (file.size() < kProgramHeader) {
            error = std::string(path) + " is too short";
            return false;
        }
        uint32_t start;
        std::memcpy(&start, file.data() + 0x18, 4);
        out.push_back({start, std::vector<uint8_t>(file.begin() + kProgramHeader, file.end())});
        return true;
    }
    std::vector<disc_container::Chunk> chunks;
    if (!disc_container::read_chunks(file, chunks, error)) {
        error = std::string(path) + ": " + error;
        return false;
    }
    for (disc_container::Chunk& chunk : chunks) {
        if (chunk.type == disc_container::kProgramCode || chunk.type == disc_container::kCompressed4) {
            out.push_back({chunk.destination, std::move(chunk.data)});
        }
    }
    return true;
}

// The message of a table that a page lies in. A table starts with the offsets of its messages.
int message_at(const uint8_t* table, const uint8_t* page)
{
    const auto offset = [table](int message) { return read_u16(table + 2 * message); };
    const int count = offset(0) / 2;
    const ptrdiff_t at = page - table;
    if (count <= 0 || at < offset(0) || at > 0xFFFF) {
        return -1;
    }
    int found = -1;
    for (int i = 0; i < count; ++i) {
        if (offset(i) != 0 && offset(i) <= at && (found < 0 || offset(i) > offset(found))) {
            found = i;
        }
    }
    return found;
}

bool is_table(const uint8_t* table)
{
    return std::any_of(g_discTexts, g_discTexts + g_discTextCount,
                       [table](const DiscText& text) { return text.table == table; });
}

}  // namespace

namespace text_tables {

bool read(const DataFolder& data, DiscTables& out, std::string& error)
{
    if (data.region() != Region::Us && data.region() != Region::Japan) {
        error = "the data is neither the US version's nor the Japanese version's";
        return false;
    }
    const bool english = data.region() == Region::Us;
    std::vector<std::vector<uint8_t>> tables(static_cast<size_t>(g_discTextCount));
    std::map<std::string, std::vector<Memory>> files;
    for (int i = 0; i < g_discTextCount; ++i) {
        const DiscTextPlace& place = english ? g_discTexts[i].us : g_discTexts[i].japanese;
        if (place.size == 0) {
            continue;
        }
        const std::string path = place.file ? place.file : data.boot_file();
        auto found = files.find(path);
        if (found == files.end()) {
            found = files.emplace(path, std::vector<Memory>()).first;
            if (!read_memory(data, path.c_str(), found->second, error)) {
                return false;
            }
        }
        const std::vector<Memory>& memory = found->second;
        const auto part = std::find_if(memory.begin(), memory.end(), [&](const Memory& m) {
            return place.address >= m.start && place.address - m.start + place.size <= m.bytes.size();
        });
        if (part == memory.end()) {
            error = path + " doesn't hold the text it should";
            return false;
        }
        const uint8_t* at = part->bytes.data() + (place.address - part->start);
        tables[size_t(i)].assign(at, at + place.size);
    }
    out.english = english;
    out.tables = std::move(tables);
    return true;
}

void add(DiscTables&& disc)
{
    (disc.english ? g_english : g_japanese) = std::move(disc.tables);
}

void use(bool english)
{
    english = !g_english.empty() && (english || g_japanese.empty());
    const std::vector<std::vector<uint8_t>>& tables = english ? g_english : g_japanese;
    if (tables.empty()) {
        return;
    }
    for (int i = 0; i < g_discTextCount; ++i) {
        const DiscText& text = g_discTexts[i];
        std::memset(text.table, 0, text.room);
        std::memcpy(text.table, tables[size_t(i)].data(), tables[size_t(i)].size());
    }
    g_englishVersion = english ? 1 : 0;
}

std::vector<OpenBox> remember_boxes()
{
    std::vector<OpenBox> boxes;
    for (int box = 0; box < MESSAGE_WINDOW_COUNT; ++box) {
        uint8_t *table = nullptr, *page = nullptr;
        if (!OpenMessageBoxText(box, &table, &page) || !is_table(table)) {
            continue;
        }
        const int message = message_at(table, page);
        if (message >= 0) {
            boxes.push_back({box, table, message, g_englishVersion ? 2 : 12});
        }
    }
    return boxes;
}

void reopen_boxes(const std::vector<OpenBox>& boxes)
{
    for (const OpenBox& open : boxes) {
        ReopenMessageBox(open.box, open.table, open.message, open.column_width);
    }
}

std::string place_name(int stage, int area)
{
    const DiscText* const end = g_discTexts + g_discTextCount;
    const DiscText* const table = std::find_if(g_discTexts, end, [](const DiscText& text) {
        return text.table == reinterpret_cast<const uint8_t*>(g_locationNames);
    });
    if (g_english.empty() || table == end) {
        return {};
    }
    // Each area (the stage and the area in the upper byte) with its names, as DrawAreaLocationName reads them
    const uint16_t key = uint16_t(stage | area << 8);
    const AreaName* name = g_areaNames;
    while (uint8_t(name->key) != 0xFF && name->key != key) {
        ++name;
    }
    if (uint8_t(name->key) == 0xFF) {
        return {};
    }
    // The US text's letters are one byte each, with A to Z from 0x14, a to z from 0x2E and digits by their value.
    // A code from MESSAGE_COMMAND on ends a name or begins a command.
    const uint8_t* const names = g_english[size_t(table - g_discTexts)].data();
    auto text = [names](int index) {
        const uint8_t* at = names + read_u16(names + 2 * index);
        std::string out;
        for (; *at < MESSAGE_COMMAND; ++at) {
            const uint8_t c = *at;
            if (c >= 0x14 && c < 0x2E) {
                out += char('A' + c - 0x14);
            } else if (c >= 0x2E && c < 0x48) {
                out += char('a' + c - 0x2E);
            } else if (c < 10) {
                out += char('0' + c);
            } else if (c == 0x4C) {
                out += ' ';
            } else if (c == 0x0C) {
                out += '\'';
            } else if (c == 0x59) {
                out += ',';
            } else if (c == 0x5B) {
                out += '.';
            } else if (c >= 0xEA) {
                ++at;  // a large glyph takes two bytes
            }
        }
        return out;
    };
    const std::string place = text((name->nameIds >> 8) & 31), part = text((name->nameIds & 255) + 32);
    return part.empty() ? place : place.empty() ? part : place + ", " + part;
}

}  // namespace text_tables
