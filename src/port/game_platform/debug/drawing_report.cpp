#include "game_platform/debug/drawing_report.h"

#include "game_platform/drawing/game_display.h"
#include "game_platform/drawing/ps1_gpu.h"
#include "game_platform/text/message_text.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <deque>
#include <memory>
#include <mutex>
#include <set>
#include <string_view>
#include <thread>

namespace drawing_report {
namespace {

std::string (*g_describe_screen)(const uint32_t* mark, uint32_t length) = nullptr;

// The kinds of notes. Each note starts with a word of its kind and how many words follow (kind | count << 8).
enum Kind : uint32_t {
    kLine,  // texts, with where they start in the frame's texts and their length
    kWriter,
    kItem,
    kPacket,  // packets, with their place and length (place | length << 16), item, drawing mode, then their words
    kMade,
    kMadeAtFirstPacket,
    kReplaced,
    kDrawn,  // how a shape was drawn, with `how`, its settings packed in one word, its model, then its corners
    kWords,  // the words of the packet noted last
    // a made shape's float corners and texture places, after a word with the corner count and which of them follow
    kExactPlaces,
};
constexpr uint32_t kMostWords = 64;  // kept of a packet, its first word (the link) included
constexpr uint32_t kPointerWords = sizeof(uintptr_t) / 4;

constexpr double kKeptSeconds = 5;
constexpr size_t kMostKeptBytes = size_t(64) << 20;

// Bits of a drawn note's settings word
constexpr uint32_t kKept = 1 << 2, kDrawingOrder = 1 << 3, kOnce = 1 << 4, kFog = 1 << 5;
constexpr uint32_t kSharedPlane = 1u << 31;

const char* blend_name(uint32_t page)
{
    static const char* const names[] = {"half and half", "adds light", "takes away light",
                                        "adds a quarter of the light"};
    return names[(page >> 5) & 3];
}

std::string texture_place(uint32_t page)
{
    static const char* const depths[] = {"4", "8", "15", "15"};
    char text[64];
    std::snprintf(text, sizeof(text), "texture page (%u, %u) at %s bits", (page & 15) * 64, (page & 16) ? 256 : 0,
                  depths[(page >> 7) & 3]);
    return text;
}

std::string color_name(uint32_t color)
{
    char text[32];
    std::snprintf(text, sizeof(text), "%u %u %u", color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF);
    return text;
}

// `mode` is the drawing mode in effect, whose texture page a shape without one of its own uses
std::string describe_shape(const uint32_t* packet, uint32_t code, uint32_t mode)
{
    const bool textured = code & ps1_gpu::kTextured, see_through = code & ps1_gpu::kSeeThrough,
               raw = code & ps1_gpu::kRawTexture;
    uint32_t page = mode & 0xFFFF, clut = 0;
    std::string text;
    char part[64];
    if (code < ps1_gpu::kLine) {
        const bool shaded = code & ps1_gpu::kShaded, four = code & ps1_gpu::kFourCorners;
        text = std::string(shaded ? "shaded " : "") + (textured ? "textured " : "") +
               (four ? "four-cornered shape" : "triangle");
        if (textured) {
            clut = packet[3] >> 16;
            page = packet[3 + ps1_gpu::layout_of(code).stride] >> 16;
        }
        if (!shaded && !(textured && raw)) {
            text += ", color " + color_name(packet[1]);
        }
    } else if (code < ps1_gpu::kRectangle) {
        const bool shaded = code & ps1_gpu::kShaded;
        text = std::string(shaded ? "shaded " : "") +
               ((code & ps1_gpu::kPolyline) ? "line through several corners" : "line");
        if (!shaded) {
            text += ", color " + color_name(packet[1]);
        }
    } else {
        int width = ps1_gpu::rectangle_side(code), height = width;
        if (width == 0) {
            const uint32_t sizes = packet[textured ? 4 : 3];
            width = int(sizes & 0xFFFF);
            height = int(sizes >> 16);
        }
        std::snprintf(part, sizeof(part), "%s %d x %d", textured ? "sprite" : "tile", width, height);
        text = part;
        if (textured) {
            clut = packet[3] >> 16;
        }
        if (!(textured && raw)) {
            text += ", color " + color_name(packet[1]);
        }
    }
    if (see_through) {
        text += std::string(", see-through: ") + blend_name(page);
    }
    if (textured) {
        text += "; " + texture_place(page);
        if (((page >> 7) & 3) < 2) {
            std::snprintf(part, sizeof(part), ", palette (%u, %u)", (clut & 63) * 16, (clut >> 6) & 511);
            text += part;
        }
        if (raw) {
            text += ", texture colors as they are";
        }
    }
    return text;
}

std::string describe_packet(const uint32_t* packet, uint32_t length, uint32_t mode)
{
    const uint32_t word = packet[1], code = word >> 24;
    char text[200];
    if (ps1_gpu::is_shape(code)) {
        return describe_shape(packet, code, mode);
    }
    if (code == ps1_gpu::kClearTextureCache && length >= 5 && (packet[2] >> 24) == ps1_gpu::kCopyRectangle) {
        std::snprintf(text, sizeof(text), "copies from (%u, %u), %u x %u, to (%u, %u)", packet[3] & 0x3FF,
                      packet[3] >> 16 & 0x1FF, packet[5] & 0xFFFF, packet[5] >> 16, packet[4] & 0x3FF,
                      packet[4] >> 16 & 0x1FF);
        return text;
    }
    switch (word & 0xFF000000) {
    case game_display::kScreenOverlayBegin:
        return "a screen overlay begins: what follows is stretched over the whole screen, not narrowed";
    case game_display::kScreenOverlayEnd:
        return "the screen overlay ends";
    case game_display::kScreenSideBegin:
        return (word & 3) == 1 ? "a part of the HUD kept to the left side begins"
                               : "a part of the HUD kept to the right side begins";
    case game_display::kScreenSideEnd:
        return "the part of the HUD kept to one side ends";
    case game_display::kSlideBegin:
        return "2D that scrolls begins: between frames it goes on from where the frame before had it";
    case game_display::kSlideEnd:
        return "the 2D that scrolls ends";
    case game_display::kShiftBegin:
        return "2D that scrolls both ways begins: between frames it goes on from where the frame before had it";
    case game_display::kMinimapBegin:
        return "the minimap begins: between game frames it scrolls with MegaMan's place in the frame";
    case game_display::kMinimapEnd:
        return "the minimap ends";
    case game_display::kScreenRipple:
        return "the screen ripple (each line of the frame taken from a line along a sine wave)";
    case game_display::kUIMark:
        return g_describe_screen ? g_describe_screen(packet, length)
                                 : "a screen drawn at every frame from the game's state";
    case game_display::kMessageText:
        return message_text::describe(packet, length);
    case game_display::kTextLine: {
        using namespace game_display;
        std::string line;
        for (uint32_t i = kTextCharacters; i <= length; ++i) {
            for (const uint32_t character : {packet[i] & 0xFFFF, packet[i] >> 16}) {
                if (character != 0) {
                    line += character < 0x80 ? char(character) : '?';
                }
            }
        }
        std::snprintf(text, sizeof(text), "a line of text in sharp letters at (%.2f, %.2f), %.2f pixels high%s: ",
                      float(int16_t(packet[kTextPlace])) / kTextPixelSteps,
                      float(int16_t(packet[kTextPlace] >> 16)) / kTextPixelSteps,
                      float(packet[kTextStyle] & kTextSizeBits) / kTextPixelSteps,
                      (packet[kTextStyle] & kTextBold) ? ", bold" : "");
        return text + ("\"" + line + "\"");
    }
    }
    switch (code) {
    case ps1_gpu::kFillRectangle:
        std::snprintf(text, sizeof(text), "fills (%u, %u), %u x %u, with color %s", packet[2] & 0xFFFF, packet[2] >> 16,
                      packet[3] & 0xFFFF, packet[3] >> 16, color_name(word).c_str());
        return text;
    case ps1_gpu::kSetDrawingMode:
        std::snprintf(text, sizeof(text), "drawing mode: %s, see-through %s%s", texture_place(word).c_str(),
                      blend_name(word), length > 1 ? ", with more drawing settings" : "");
        return text;
    case ps1_gpu::kSetTextureWindow:
        return "texture window (a part of the texture page repeated)";
    case ps1_gpu::kSetAreaTopLeft:
        if (length >= 2 && (packet[2] >> 24) == ps1_gpu::kSetAreaBottomRight) {
            std::snprintf(text, sizeof(text), "the drawing area: from (%d, %d) to (%d, %d)",
                          ps1_gpu::area_corner_x(word), ps1_gpu::area_corner_y(word),
                          ps1_gpu::area_corner_x(packet[2]), ps1_gpu::area_corner_y(packet[2]));
        } else {
            std::snprintf(text, sizeof(text), "the drawing area's top left corner: (%d, %d)",
                          ps1_gpu::area_corner_x(word), ps1_gpu::area_corner_y(word));
        }
        return text;
    case ps1_gpu::kSetAreaBottomRight:
        std::snprintf(text, sizeof(text), "the drawing area's bottom right corner: (%d, %d)",
                      ps1_gpu::area_corner_x(word), ps1_gpu::area_corner_y(word));
        return text;
    case ps1_gpu::kSetDrawingOffset:
        std::snprintf(text, sizeof(text), "the drawing offset: (%d, %d)", int(int32_t(word << 21) >> 21),
                      int(int32_t(word << 10) >> 21));
        return text;
    case ps1_gpu::kSetMaskBit:
        return (word & 1) ? "what is drawn next gets the mask bit" : "what is drawn next no longer gets the mask bit";
    default:
        std::snprintf(text, sizeof(text), "command %02X, which isn't drawn", code);
        return text;
    }
}

// The graphics card's time for each kind of task, over `frames` frames
std::string times_text(const char* heading, const GameRenderer::CardTimes& t, int frames)
{
    const double n = frames > 0 ? frames : 1;
    const double* ms = t.milliseconds;
    const int* count = t.count;
    double total = 0;
    for (double each : t.milliseconds) {
        total += each;
    }
    char text[700];
    std::snprintf(text, sizeof(text),
                  "%s: %.2f ms in all. 3D: solid shapes %.2f ms (%.0f batches), see-through shapes "
                  "%.2f ms (%.0f batches). 2D: %.2f ms (%.0f batches). Frame copies to read %.2f ms (%.0f), texture "
                  "layers %.2f ms (%.0f), letters %.2f ms (%.0f), frame copies %.2f ms (%.0f), reading back "
                  "%.2f ms (%.0f). Showing the frame in the window %.2f ms.\n",
                  heading, total / n, ms[GameRenderer::kTimed3dSolid] / n,
                  count[GameRenderer::kTimed3dSolid] / n, ms[GameRenderer::kTimed3dSeeThrough] / n,
                  count[GameRenderer::kTimed3dSeeThrough] / n, ms[GameRenderer::kTimed2d] / n, count[GameRenderer::kTimed2d] / n,
                  ms[GameRenderer::kTimedReadCopies] / n, count[GameRenderer::kTimedReadCopies] / n,
                  ms[GameRenderer::kTimedLayers] / n, count[GameRenderer::kTimedLayers] / n,
                  ms[GameRenderer::kTimedUploads] / n, count[GameRenderer::kTimedUploads] / n, ms[GameRenderer::kTimedCopies] / n,
                  count[GameRenderer::kTimedCopies] / n, ms[GameRenderer::kTimedReadBack] / n, count[GameRenderer::kTimedReadBack] / n,
                  ms[GameRenderer::kTimedWindow] / n);
    return text;
}

bool card_sent(const GameRenderer::CardTimes& t)
{
    return std::any_of(std::begin(t.count), std::end(t.count), [](int each) { return each > 0; });
}

void write_bytes(std::FILE* file, const uint8_t* bytes, size_t count)
{
    static const char kDigits[] = "0123456789ABCDEF";
    std::string text(count * 2, '0');
    for (size_t i = 0; i < count; ++i) {
        text[2 * i] = kDigits[bytes[i] >> 4];
        text[2 * i + 1] = kDigits[bytes[i] & 15];
    }
    std::fwrite(text.data(), 1, text.size(), file);
}

void write_shown(std::FILE* file, const FrameStart& start)
{
    std::fprintf(file, "Shown: the frame at (%d, %d), %d x %d%s\n", start.shown.x, start.shown.y,
                 start.shown.width, start.shown.height,
                 start.display_on ? "" : "; the display is off, so the screen is black");
}

// Writes a packet's words as the game wrote them, from the one after its link, of which `kept` are noted
void write_words(std::FILE* file, const uint32_t* packet, uint32_t length, uint32_t kept)
{
    std::fputs("     packet", file);
    for (uint32_t i = 1; i <= std::min({length, kept - 1, 24u}); ++i) {
        std::fprintf(file, " %08X", packet[i]);
    }
    std::fputs(length > 24 ? " ...\n" : "\n", file);
}

void write_drawn(std::FILE* file, const uint32_t* note)
{
    uintptr_t pointer = 0;
    std::memcpy(&pointer, note, sizeof(pointer));
    const char* const how = reinterpret_cast<const char*>(pointer);
    const uint32_t settings = note[kPointerWords];
    const int model = int(note[kPointerWords + 1]) - 1;
    const size_t corners = (settings >> 6) & 7;
    const float* const screen = reinterpret_cast<const float*>(note + kPointerWords + 2);
    const float* const depth = screen + 2 * corners;
    static const char* const tests[] = {"without the depth test", "depth-tested, keeping its depth",
                                        "drawn over everything, keeping its depth", "depth-tested, keeping no depth"};
    std::string text = std::string("drawn ") + how + ", " + tests[settings & 3];
    char part[96];
    if (settings & kKept) {
        text += ", held back until the solid 3D is drawn";
    }
    if (settings & kDrawingOrder) {
        text += ", showing where the solid 3D there came earlier in the game's order";
    }
    if (settings & kOnce) {
        text += ", darkening each pixel once";
    }
    if (settings & kFog) {
        text += ", with the smooth fog";
    }
    if (settings & kSharedPlane) {
        text += ", in one plane with others of its model or map piece, so the last one drawn shows";
    }
    if (const uint32_t decal = (settings & ~kSharedPlane) >> 16) {
        std::snprintf(part, sizeof(part), ", a decal that still shows up to %u units behind", decal);
        text += part;
    }
    if (model >= 0) {
        std::snprintf(part, sizeof(part), ", part of model %d", model);
        text += part;
    }
    if (const uint32_t owner = (settings >> 9) & 127) {
        std::snprintf(part, sizeof(part), ", owner mark %u", owner);
        text += part;
    }
    text += corners > 1 ? "; corners" : "; corner";
    for (size_t i = 0; i < corners; ++i) {
        if (depth[i] == 1.0f) {
            std::snprintf(part, sizeof(part), " (%.2f, %.2f)", screen[2 * i], screen[2 * i + 1]);
        } else {
            std::snprintf(part, sizeof(part), " (%.2f, %.2f at %.0f)", screen[2 * i], screen[2 * i + 1], depth[i]);
        }
        text += part;
    }
    std::fprintf(file, "     %s\n", text.c_str());
}

void write_exact_places(std::FILE* file, const uint32_t* note, uint32_t count)
{
    const size_t corners = note[0] & 7;
    float values[20] = {};
    std::memcpy(values, note + 1, std::min<size_t>(count - 1, std::size(values)) * sizeof(float));
    const float* at = values;
    if (note[0] >> 8 & 1) {
        std::fputs("     made with the corners", file);
        for (size_t i = 0; i < corners; ++i) {
            const float x = at[i], y = at[corners + i], distance = at[2 * corners + i];
            if (distance > 0) {
                std::fprintf(file, " (%.2f, %.2f at %.0f)", x, y, distance);
            } else {
                std::fprintf(file, " (%.2f, %.2f)", x, y);
            }
        }
        std::fputs("\n", file);
        at += 3 * corners;
    }
    if (note[0] >> 9 & 1) {
        std::fputs("     made with the texture places", file);
        for (size_t i = 0; i < corners; ++i) {
            std::fprintf(file, " (%.2f, %.2f)", at[2 * i], at[2 * i + 1]);
        }
        std::fputs("\n", file);
    }
}

void write_frame(std::FILE* file, const FrameNotes& frame)
{
    const FrameStart& start = frame.start;
    if (frame.not_drawn) {
        std::fprintf(file, "\n=== Frame %u ===\nNot drawn: %s.\n", start.frame, frame.not_drawn);
        write_shown(file, start);
        return;
    }
    char name[64];
    std::snprintf(name, sizeof(name), "Frame %u%s at %.0f%%", start.frame, start.again ? " again" : "",
                  start.progress * 100);
    std::fprintf(file, "\n=== %s ===\n", name);
    if (!start.again) {
        std::fprintf(file, "Where: %s\n", start.where.c_str());
        std::fprintf(file, "MegaMan: at %d %d %d, turned %d %d %d\n", start.place[0], start.place[1],
                     start.place[2], start.turn[0], start.turn[1], start.turn[2]);
        std::fprintf(file, "Between frames: %s\n",
                     start.cut       ? "a cut, no frames between"
                     : start.carried ? "going on from the frame before, moved along across a walk-through exit"
                                     : "going on from the frame before");
        std::fputs("Camera: ", file);
        write_bytes(file, start.camera, sizeof(start.camera));
        std::fputs("\nView: ", file);
        write_bytes(file, start.view, sizeof(start.view));
        std::fputs("\n", file);
        write_shown(file, start);
        std::fprintf(file, "Drawing area: from x %g, %g wide\n", start.frame_left, start.frame_width);
        if (!start.fog_on) {
            std::fputs("Fog: the game's palettes, since the area has no fog\n", file);
        } else if (start.fog_palettes == 0) {
            std::fputs("Fog: none measured yet\n", file);
        } else {
            std::fprintf(file, "Fog: color %.0f %.0f %.0f, measured from %zu palettes; steps 1 to 7 go",
                         start.fog_color[0], start.fog_color[1], start.fog_color[2], start.fog_palettes);
            for (int step = 1; step < 8; ++step) {
                std::fprintf(file, " %.0f%%", start.fog_strengths[step] * 100);
            }
            std::fputs(" of the way\n", file);
        }
    }
    std::fputs(start.comparison.c_str(), file);
    if (card_sent(start.card)) {
        std::fputs(times_text("Graphics card, the frame before", start.card, 1).c_str(), file);
    }
    std::fputs("\n", file);

    int number = 0;
    const uint32_t* last = nullptr;  // the packet noted last, from its link
    uint32_t last_length = 0, last_kept = 0;
    const std::vector<uint32_t>& notes = frame.notes;
    for (size_t at = 0; at < notes.size();) {
        const uint32_t kind = notes[at] & 0xFF, count = notes[at] >> 8;
        const uint32_t* const note = notes.data() + at + 1;
        at += 1 + count;
        switch (kind) {
        case kLine:
            std::fwrite(frame.texts.data() + note[0], 1, note[1], file);
            break;
        case kWriter:
        case kItem:
            std::fprintf(file, "     %.*s\n", int(note[1]), frame.texts.data() + note[0]);
            break;
        case kPacket:
        case kMade:
        case kMadeAtFirstPacket:
        case kReplaced: {
            const int place = int16_t(note[0] & 0xFFFF);
            const uint32_t length = note[0] >> 16;
            const int item = int(note[1]);
            last = note + 3;
            last_length = length;
            last_kept = count - 3;
            if (kind == kMade) {
                std::fprintf(file, "#%d  3D place %d, remade (item %d)\n", ++number, place, item);
            } else if (kind == kMadeAtFirstPacket) {
                std::fprintf(file, "#%d  remade (item %d)\n", ++number, item);
            } else if (place >= 0) {
                std::fprintf(file, "#%d  3D place %d\n", ++number, place);
            } else {
                std::fprintf(file, "#%d\n", ++number);
            }
            std::fprintf(file, "     %s\n", describe_packet(last, std::min(length, last_kept - 1), note[2]).c_str());
            if (kind == kReplaced) {
                std::fprintf(file, "     left out: item %d's shapes are remade\n", item);
                write_words(file, last, last_length, last_kept);
            }
            break;
        }
        case kDrawn:
            write_drawn(file, note);
            break;
        case kWords:
            if (last) {
                write_words(file, last, last_length, last_kept);
            }
            break;
        case kExactPlaces:
            write_exact_places(file, note, count);
            break;
        }
    }

    const Counts& c = frame.counts;
    std::fprintf(file,
                 "\n%s in short: %d packets; %d solid 3D shapes, %d see-through 3D shapes (%d of them shadows), "
                 "%d flat shapes",
                 name, c.packets, c.solid_3d, c.see_through_3d, c.shadows, c.flat);
    if (c.screen_shapes) {
        std::fprintf(file, " (%d of them drawn by the screens at their marks)", c.screen_shapes);
    }
    std::fprintf(file, ", %d settings and markers",
                 c.packets - c.solid_3d - c.see_through_3d - (c.flat - c.screen_shapes) - c.left_out);
    if (c.left_out) {
        std::fprintf(file, ", %d left out", c.left_out);
    }
    if (c.made || c.replaced) {
        std::fprintf(file, "; %d of the packets remade, in place of %d of the game's", c.made, c.replaced);
    }
    if (c.lost) {
        std::fprintf(file, "; %d made shapes lost, their place passed before they were reached", c.lost);
    }
    std::fputs(".\n", file);
}

// Makes the reports' text and writes it, a report at a time, in the order its parts come
class Writer {
public:
    struct Task {
        enum Kind { kOpen, kText, kFrame, kClose } kind;
        std::string text;  // the file's path for kOpen, else the text that comes next (kOpen's after the path)
        std::string more;
        std::shared_ptr<const FrameNotes> frame;
    };

    ~Writer() { finish(); }

    void add(Task&& task)
    {
        std::lock_guard lock(lock_);
        if (!thread_.joinable()) {
            thread_ = std::thread([this] { run(); });
        }
        queue_.push_back(std::move(task));
        ready_.notify_one();
    }

    void finish()
    {
        {
            std::lock_guard lock(lock_);
            quitting_ = true;
            ready_.notify_one();
        }
        if (thread_.joinable()) {
            thread_.join();
        }
        quitting_ = false;
    }

private:
    void run()
    {
        std::FILE* file = nullptr;
        for (;;) {
            Task task;
            {
                std::unique_lock lock(lock_);
                ready_.wait(lock, [this] { return quitting_ || !queue_.empty(); });
                if (queue_.empty()) {
                    return;
                }
                task = std::move(queue_.front());
                queue_.pop_front();
            }
            switch (task.kind) {
            case Task::kOpen:
                file = std::fopen(task.text.c_str(), "wb");
                if (file) {
                    std::setvbuf(file, nullptr, _IOFBF, 1 << 20);
                    std::fputs(task.more.c_str(), file);
                }
                break;
            case Task::kText:
                if (file) {
                    std::fputs(task.text.c_str(), file);
                }
                break;
            case Task::kFrame:
                if (file) {
                    write_frame(file, *task.frame);
                }
                break;
            case Task::kClose:
                if (file) {
                    std::fputs(task.text.c_str(), file);
                    std::fclose(file);
                    file = nullptr;
                }
                break;
            }
        }
    }

    std::mutex lock_;
    std::condition_variable ready_;
    std::deque<Task> queue_;
    bool quitting_ = false;
    std::thread thread_;
};

Writer g_writer;

// The frame being noted, and the frames kept from before it
std::shared_ptr<FrameNotes> g_frame;
std::deque<std::shared_ptr<FrameNotes>> g_kept;
size_t g_kept_bytes = 0;
bool g_keep_recent = false;
// A frame no longer kept, whose room the next frame's notes take
std::shared_ptr<FrameNotes> g_spare;
size_t g_room = 1 << 12;  // the words a frame's notes are given room for at first, about what the frame before took

// The report taking frames
struct Report {
    bool open = false;
    bool begun = false;  // a game frame's first frame has come, so the frames drawn again belong to the report
    int left = 0;        // game frames still to take
    std::set<uintptr_t> described;
    GameRenderer::CardTimes card;  // summed over the frames taken that were timed
    int timed = 0;
    std::string (*name_functions)(const std::vector<uintptr_t>& addresses) = nullptr;
};
Report g_report;

size_t bytes_of(const FrameNotes& frame)
{
    return sizeof(FrameNotes) + frame.notes.capacity() * sizeof(uint32_t) + frame.texts.capacity() +
           frame.start.where.capacity() + frame.start.comparison.capacity() +
           frame.described.capacity() * sizeof(uintptr_t);
}

// Ends the report taking frames, with its summary
void close_report()
{
    std::string summary = "\n=== Summary ===\n";
    summary += g_report.timed > 0 ? times_text("On average the graphics card took", g_report.card, g_report.timed)
                                  : "This graphics card can't time its work.\n";
    const std::string names =
        g_report.described.empty() || !g_report.name_functions
            ? std::string()
            : g_report.name_functions({g_report.described.begin(), g_report.described.end()});
    if (!names.empty()) {
        summary += "The update functions named above by their addresses:\n" + names;
    }
    g_writer.add({Writer::Task::kClose, std::move(summary), {}, {}});
    g_report = {};
}

// Keeps a frame's notes for later reports and gives them to the report taking frames. True when it ended the report.
bool keep(const std::shared_ptr<FrameNotes>& frame)
{
    if (g_keep_recent) {
        g_kept.push_back(frame);
        g_kept_bytes += bytes_of(*frame);
        const uint64_t kept_ticks = uint64_t(kKeptSeconds * double(SDL_GetPerformanceFrequency()));
        while (g_kept.size() > 1 &&
               (frame->time - g_kept.front()->time > kept_ticks || g_kept_bytes > kMostKeptBytes)) {
            g_kept_bytes -= bytes_of(*g_kept.front());
            if (g_kept.front().use_count() == 1) {
                g_spare = std::move(g_kept.front());
            }
            g_kept.pop_front();
        }
    }
    if (!g_report.open) {
        return false;
    }
    if (!frame->start.again) {
        g_report.begun = true;
        if (g_report.left == 0) {
            close_report();
            return true;
        }
        --g_report.left;
    }
    if (g_report.begun) {
        g_report.described.insert(frame->described.begin(), frame->described.end());
        g_writer.add({Writer::Task::kFrame, {}, {}, frame});
    }
    return false;
}

// Room for a note of `count` words after its first, which says its kind
uint32_t* add_note(FrameNotes& notes, uint32_t kind, uint32_t count)
{
    const size_t at = notes.notes.size();
    notes.notes.resize(at + 1 + count);
    uint32_t* const note = notes.notes.data() + at;
    note[0] = kind | count << 8;
    return note + 1;
}

void add_text(FrameNotes& notes, uint32_t kind, std::string_view text)
{
    uint32_t* const note = add_note(notes, kind, 2);
    note[0] = uint32_t(notes.texts.size());
    note[1] = uint32_t(text.size());
    notes.texts.append(text);
}

void add_packet(FrameNotes& notes, uint32_t kind, const uint32_t* packet, uint32_t length, int place, int item,
                uint32_t mode)
{
    const uint32_t kept = std::min(length + 1, kMostWords);
    uint32_t* const note = add_note(notes, kind, 3 + kept);
    note[0] = uint32_t(uint16_t(place)) | std::min(length, 0xFFFFu) << 16;
    note[1] = uint32_t(item);
    note[2] = mode;
    std::memcpy(note + 3, packet, kept * sizeof(uint32_t));
}

}  // namespace

void describe_screens_with(std::string (*describe)(const uint32_t* mark, uint32_t length))
{
    g_describe_screen = describe;
}

void FrameNotes::line(const std::string& text)
{
    add_text(*this, kLine, text);
}

void FrameNotes::packet(const uint32_t* packet, uint32_t length, int place, uint32_t mode)
{
    add_packet(*this, kPacket, packet, length, place, -1, mode);
}

void FrameNotes::writer(const std::string& text)
{
    add_text(*this, kWriter, text);
}

void FrameNotes::made(const uint32_t* packet, uint32_t length, int place, int item, uint32_t mode)
{
    add_packet(*this, kMade, packet, length, place, item, mode);
}

void FrameNotes::made_at_first_packet(const uint32_t* packet, uint32_t length, int item, uint32_t mode)
{
    add_packet(*this, kMadeAtFirstPacket, packet, length, -1, item, mode);
}

void FrameNotes::item(const std::string& text)
{
    add_text(*this, kItem, text);
}

void FrameNotes::replaced(const uint32_t* packet, uint32_t length, int place, int item, uint32_t mode)
{
    add_packet(*this, kReplaced, packet, length, place, item, mode);
}

// Its settings go in one word, the depth test in bits 0-1, held back, drawn by the drawing order, darkening
// once and the smooth fog in bits 2-5, the corners 6-8, the owner mark 9-15, the decal's reach 16-30, a plane shared
// with others of its model 31
void FrameNotes::drawn(const char* how, const renderer::DepthSettings& settings, bool kept, const float* screen,
                       const float* depth, size_t corners, int model)
{
    corners = std::min<size_t>(corners, 4);
    uint32_t* const note = add_note(*this, kDrawn, kPointerWords + 2 + uint32_t(corners) * 3);
    const uintptr_t pointer = reinterpret_cast<uintptr_t>(how);
    std::memcpy(note, &pointer, sizeof(pointer));
    note[kPointerWords] = uint32_t(settings.test & 3) | (kept ? kKept : 0) |
                          (settings.drawing_order ? kDrawingOrder : 0) | (settings.once ? kOnce : 0) |
                          (settings.fog ? kFog : 0) | uint32_t(corners) << 6 | uint32_t(settings.owner & 127) << 9 |
                          uint32_t(settings.decal) << 16 |
                          (settings.shared_plane[0] | settings.shared_plane[1] ? kSharedPlane : 0);
    note[kPointerWords + 1] = uint32_t(model + 1);
    std::memcpy(note + kPointerWords + 2, screen, corners * 2 * sizeof(float));
    std::memcpy(note + kPointerWords + 2 + corners * 2, depth, corners * sizeof(float));
}

void FrameNotes::words()
{
    notes.push_back(kWords);
}

void FrameNotes::exact_places(size_t corners, const float* x, const float* y, const float* distance,
                              const float* texture)
{
    corners = std::min<size_t>(corners, 4);
    const size_t count = (x ? 3 * corners : 0) + (texture ? 2 * corners : 0);
    uint32_t* const note = add_note(*this, kExactPlaces, uint32_t(1 + count));
    note[0] = uint32_t(corners) | (x ? 1u << 8 : 0u) | (texture ? 1u << 9 : 0u);
    uint32_t* at = note + 1;
    if (x) {
        std::memcpy(at, x, corners * sizeof(float));
        std::memcpy(at + corners, y, corners * sizeof(float));
        std::memcpy(at + 2 * corners, distance, corners * sizeof(float));
        at += 3 * corners;
    }
    if (texture) {
        std::memcpy(at, texture, 2 * corners * sizeof(float));
    }
}

FrameNotes& begin_frame(FrameStart&& start)
{
    if (g_spare) {
        g_frame = std::move(g_spare);
        g_frame->not_drawn = nullptr;
        g_frame->notes.clear();
        g_frame->texts.clear();
        g_frame->described.clear();
    } else {
        g_frame = std::make_shared<FrameNotes>();
        g_frame->notes.reserve(g_room);
    }
    g_frame->time = SDL_GetPerformanceCounter();
    if (g_report.open && card_sent(start.card)) {
        for (int kind = 0; kind < GameRenderer::kTimedKinds; ++kind) {
            g_report.card.milliseconds[kind] += start.card.milliseconds[kind];
            g_report.card.count[kind] += start.card.count[kind];
        }
        ++g_report.timed;
    }
    g_frame->start = std::move(start);
    return *g_frame;
}

bool end_frame(const Counts& counts)
{
    if (!g_frame) {
        return false;
    }
    g_frame->counts = counts;
    g_room = g_frame->notes.size() + g_frame->notes.size() / 8 + 64;
    const bool last = keep(g_frame);
    g_frame.reset();
    return last;
}

bool frame_not_drawn(uint32_t frame, const char* why, PixelRect shown, bool display_on)
{
    if (!noting()) {
        return false;
    }
    auto notes = std::make_shared<FrameNotes>();
    notes->start.frame = frame;
    notes->start.shown = shown;
    notes->start.display_on = display_on;
    notes->not_drawn = why;
    notes->time = SDL_GetPerformanceCounter();
    return keep(notes);
}

bool start(const std::string& path, int frames, bool before, const std::string& settings,
           std::string (*name_functions)(const std::vector<uintptr_t>& addresses))
{
    if (g_report.open || frames <= 0) {
        return false;
    }
    char when[64] = "";
    const std::time_t now = std::time(nullptr);
    if (const std::tm* local = std::localtime(&now)) {
        std::strftime(when, sizeof(when), "%Y-%m-%d %H:%M", local);
    }
    char first[300];
    if (before) {
        const auto kept =
            std::count_if(g_kept.begin(), g_kept.end(), [](const auto& frame) { return !frame->start.again; });
        std::snprintf(first, sizeof(first),
                      "The %d game frames kept from before F11 was pressed and the %d after it, written %s, program "
                      "built %s.\n\n",
                      int(kept), frames, when, __DATE__);
    } else {
        std::snprintf(first, sizeof(first), "%d game frames, written %s, program built %s.\n\n", frames, when,
                      __DATE__);
    }
    std::string header = "Elysium: drawing report\n";
    header += first;
    header += settings;
    header +=
        "How to read this\n"
        "  Each frame starts with where it is: the stage and area, MegaMan's place and turn, and the\n"
        "  game's camera and view as bytes, which put an emulator at the same spot for comparing.\n"
        "  Then it lists every packet the game sent to the graphics chip, in the order it is drawn:\n"
        "  first what the packet is, then how it was drawn, then the packet's words as the game\n"
        "  wrote them (to compare with the game's code). Positions are PS1 pixels: the screen is\n"
        "  320 x 240, x to the right and y down. \"3D place\" is a packet's place in the game's 3D\n"
        "  drawing list: the game puts a shape there by a quarter of its distance and draws larger\n"
        "  places first, so farther things go first. A 3D corner carries its distance (\"at 2992\").\n"
        "  See-through 3D shapes are held back and drawn after all the solid 3D, at layer 3.\n"
        "  At a higher frame rate each game frame is drawn more than once, its motion part of the way\n"
        "  from the game frame before, and \"at 40%\" says how far. The first comes with where it is; the\n"
        "  ones drawn again follow with only what they draw.\n"
        "  The graphics card's times are measured at the speed it runs at the moment. A card with little\n"
        "  to do slows down to save power, and writing this report leaves it little to do, so these\n"
        "  times can come out several times longer than at full speed. Compare them with each other.\n";
    g_writer.add({Writer::Task::kOpen, path, std::move(header), {}});
    if (before) {
        for (const auto& frame : g_kept) {
            g_report.described.insert(frame->described.begin(), frame->described.end());
            g_writer.add({Writer::Task::kFrame, {}, {}, frame});
        }
        g_writer.add({Writer::Task::kText, "\n=== F11 was pressed here. The frames after it follow. ===\n", {}, {}});
    }
    g_report.open = true;
    g_report.begun = before;
    g_report.left = frames;
    g_report.name_functions = name_functions;
    SDL_Log("Writing the drawing report to %s", path.c_str());
    return true;
}

bool writing()
{
    return g_report.open;
}

void keep_recent(bool keep)
{
    g_keep_recent = keep;
    if (!keep) {
        g_kept.clear();
        g_kept_bytes = 0;
    }
}

bool keeping_recent()
{
    return g_keep_recent;
}

bool noting()
{
    return g_keep_recent || writing();
}

void finish()
{
    g_writer.finish();
}

}  // namespace drawing_report
