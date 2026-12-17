#include "game_platform/frame_interpolation/internal.h"

#include <bitset>
#include <cstdlib>

namespace frame_interpolation {

namespace {

// Where a scrolled strip's window starts, in rows from the strip's start, with its counter going on by `counted` a
// frame. It goes on evenly within half a step of where the game's last copy put it, and exactly there when the counter
// goes a whole step a frame.
double window_row(const ScrolledCopy& copy, int counted)
{
    const int step = 1 << copy.shift, counts = std::min(std::abs(counted), step);
    const double offset = counts == 0 ? 0.0 : 0.5 - 0.5 * double(counts) / double(step);
    return double(copy.counter) / double(step) + (counted < 0 ? offset : -offset);
}

// The frame before's copy of the same strip by the same owner, with how far its counter went since, or nullptr when
// neither its window nor its place moved
const ScrolledCopy* copy_before(const ScrolledCopy& copy, int& counted)
{
    for (const ScrolledCopy& then : g_game_frames[g_before].scrolled_copies) {
        if (then.owner != copy.owner || then.generation != copy.generation || then.from_x != copy.from_x ||
            then.from_y != copy.from_y || then.to_x != copy.to_x || then.width != copy.width ||
            then.shift != copy.shift || then.period != copy.period || then.rotated != copy.rotated) {
            continue;
        }
        const int counts = copy.period << copy.shift;
        int moved = int((copy.counter - then.counter) % unsigned(counts));
        if (moved > counts / 2) {
            moved -= counts;
        }
        if (moved == 0 && copy.to_y == then.to_y) {
            return nullptr;
        }
        counted = moved;
        return &then;
    }
    return nullptr;
}

// The renderer's scrolled strips for the frame. Each strip the game copied in both game frames gets its window between
// the two game frames' places. A copy that came down is drawn at this game frame's place, with its window farther in
// by the rows yet to come down.
int add_texture_scrolls(float progress, bool between, renderer::List& list)
{
    int count = 0;
    for (const ScrolledCopy& copy : g_game_frames[g_drawn].scrolled_copies) {
        int counted = 0;
        const ScrolledCopy* then = between ? copy_before(copy, counted) : nullptr;
        if (!then || count == renderer::kScrolledStrips) {
            continue;
        }
        const double period = double(copy.period);
        const double from = window_row(*then, counted), to = window_row(copy, counted);
        const double moved = (to - from) - period * std::round((to - from) / period);
        const double lowered = double(copy.to_y - then->to_y);
        double row = std::fmod(from + moved * double(progress) + lowered * double(1 - progress), period);
        if (row < 0) {
            row += period;
        }
        renderer::ScrolledStrip strip;
        strip.place = {copy.to_x, copy.to_y, copy.width, copy.height};
        strip.from_x = copy.from_x;
        strip.window = int32_t(std::lround((copy.from_y + row) * renderer::kStripRowSteps));
        strip.round_first_row = copy.rotated ? copy.from_y : -1;
        list.scrolled_strip(count++, strip);
    }
    for (int strip = count; strip < renderer::kScrolledStrips; ++strip) {
        list.scrolled_strip(strip, {{}, 0, 0, -1});
    }
    return count;
}

uint32_t widened(uint16_t color)
{
    auto widen = [](uint32_t five) { return (five << 3) | (five >> 2); };
    return widen(color & 31) | widen((color >> 5) & 31) << 8 | widen((color >> 10) & 31) << 16 |
           ((color & 0x8000) ? 0xFF000000u : 0u);
}

// A color made of the 8-bit channels at `channels` with the mask bit of `game`, the color the game uploaded there. One
// the shader would read as the see-through 0 (every channel under 8, no mask bit) takes the game's.
uint32_t frame_color(const float* channels, uint16_t game)
{
    uint32_t color = (game & 0x8000) ? 0xFF000000u : 0u;
    for (int i = 0; i < 3; ++i) {
        color |= uint32_t(std::clamp(std::lround(channels[i]), 0L, 255L)) << (8 * i);
    }
    return game == 0 || ((color & 0xF8F8F8u) == 0 && !(color >> 24)) ? widened(game) : color;
}

// A palette fade's color at `index` of its rows as the fade has it, before the game cuts it to 5 bits a channel
void fade_color(const PaletteFadeDraw& fade, int index, float* channels)
{
    const uint32_t from = widened(fade.from[size_t(index)]), to = widened(fade.to[size_t(index)]);
    for (int i = 0; i < 3; ++i) {
        const float a = float((from >> (8 * i)) & 0xFF), b = float((to >> (8 * i)) & 0xFF);
        channels[i] = a + (b - a) * float(fade.blend) / 4096.0f;
    }
}

// Whether a palette row as uploaded is what the fade wrote there with LerpPackedColor
bool holds_fade(const PaletteFadeDraw& fade, int row, const uint16_t* game)
{
    const int first = (row - fade.row) * 16;
    for (int i = 0; i < 16; i += 2) {
        const uint32_t from = fade.from[size_t(first + i)] | uint32_t(fade.from[size_t(first + i + 1)]) << 16;
        const uint32_t to = fade.to[size_t(first + i)] | uint32_t(fade.to[size_t(first + i + 1)]) << 16;
        const uint32_t written = LerpPackedColor(from, to, fade.blend);
        if (game[i] != uint16_t(written) || game[i + 1] != uint16_t(written >> 16)) {
            return false;
        }
    }
    return true;
}

// Rows a fade gave their colors show its colors finer than the game's 5 bits, going between its colors at the end of
// the two frames when the same fade gave them in both. Each strip goes up in one piece, as the game uploads it.
int add_palette_blends(float progress, bool between, renderer::List& list)
{
    const GameFrame& now = g_game_frames[g_drawn];
    const GameFrame& before = g_game_frames[g_before];
    if (!between) {
        return 0;
    }
    static uint32_t blended[kPaletteRows][16];
    std::bitset<kPaletteRows> done;
    for (int row = 0; row < kPaletteRows; ++row) {
        if (now.row_fades[size_t(row)] == 0) {
            continue;
        }
        const PaletteFadeDraw& fade = now.palette_fades[size_t(now.row_fades[size_t(row)] - 1)];
        const PaletteFadeDraw* earlier = nullptr;
        if (const int then = before.row_fades[size_t(row)]; then > 0) {
            earlier = &before.palette_fades[size_t(then - 1)];
            // A step's blend only grows, so one that starts and ends in this frame is a step of one frame, shown at once
            const bool one_frame_step = fade.blend == 4096 && fade.blend <= earlier->blend;
            if (earlier->owner != fade.owner || earlier->generation != fade.generation || one_frame_step) {
                earlier = nullptr;
            }
        }
        const uint16_t* game = now.palettes.data() + size_t(row) * 16;
        float from[16][3], to[16][3];
        bool as_uploaded = true;
        for (int i = 0; i < 16; ++i) {
            fade_color(fade, (row - fade.row) * 16 + i, to[i]);
            if (earlier) {
                fade_color(*earlier, (row - earlier->row) * 16 + i, from[i]);
            } else {
                std::copy_n(to[i], 3, from[i]);
            }
            const uint32_t uploaded = widened(game[i]);
            for (int k = 0; k < 3; ++k) {
                const float channel = float((uploaded >> (8 * k)) & 0xFF);
                as_uploaded = as_uploaded && from[i][k] == channel && to[i][k] == channel;
            }
        }
        if (as_uploaded) {
            continue;
        }
        for (int i = 0; i < 16; ++i) {
            float c[3];
            for (int k = 0; k < 3; ++k) {
                c[k] = from[i][k] + (to[i][k] - from[i][k]) * progress;
            }
            blended[row][i] = frame_color(c, game[i]);
        }
        done.set(size_t(row));
    }
    // A strip's lines hold 16 rows each, side by side
    static std::vector<uint32_t> colors;
    for (int strip = 0; strip < 2; ++strip) {
        int first = 8, last = -1;
        for (int line = 0; line < 8; ++line) {
            for (int k = 0; k < 16; ++k) {
                if (done[size_t(strip * 128 + line * 16 + k)]) {
                    first = std::min(first, line);
                    last = std::max(last, line);
                }
            }
        }
        if (last < 0) {
            continue;
        }
        colors.clear();
        for (int row = strip * 128 + first * 16; row < strip * 128 + (last + 1) * 16; ++row) {
            const uint16_t* game = now.palettes.data() + size_t(row) * 16;
            for (int i = 0; i < 16; ++i) {
                colors.push_back(done[size_t(row)] ? blended[row][i] : widened(game[i]));
            }
        }
        list.load_colors({0, (strip == 0 ? 240 : 496) + first, 256, last - first + 1}, colors);
    }
    return int(done.count());
}

}  // namespace

FrameTextures add_frame_textures(float progress, bool between, renderer::List& list)
{
    FrameTextures added;
    added.strips = add_texture_scrolls(progress, between, list);
    added.palette_rows = add_palette_blends(progress, between, list);
    return added;
}

}  // namespace frame_interpolation

extern "C" {

void FIScrolledCopy(const void* owner, int fromX, int fromY, int toX, int toY, int width, int height, unsigned counter,
                    int shift, int period)
{
    using namespace frame_interpolation;
    ScrolledCopy& copy = g_game_frames[g_building].scrolled_copies.emplace_back();
    copy.owner = owner;
    copy.generation = generation_of(owner);
    copy.from_x = int16_t(fromX & 0x3FF);
    copy.from_y = int16_t(fromY & 0x1FF);
    copy.to_x = int16_t(toX & 0x3FF);
    copy.to_y = int16_t(toY & 0x1FF);
    copy.width = int16_t(width);
    copy.height = int16_t(height);
    copy.shift = shift;
    copy.period = period;
    copy.counter = counter;
}

void FIRotatedCopy(const void* owner, int fromX, int fromY, int toX, int toY, int width, int height, unsigned counter,
                   int shift)
{
    using namespace frame_interpolation;
    FIScrolledCopy(owner, fromX, fromY, toX, toY, width, height, counter, shift, height);
    g_game_frames[g_building].scrolled_copies.back().rotated = true;
}

void FIPaletteStrips(const void* first, const void* second)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    const void* strips[2] = {first, second};
    for (int strip = 0; strip < 2; ++strip) {
        if (strips[strip]) {
            std::memcpy(frame.palettes.data() + strip * kPaletteStripColors, strips[strip],
                        kPaletteStripColors * sizeof(uint16_t));
        }
    }
    // Each row has the colors of the last fade that wrote it, unless something wrote the row after it
    for (size_t n = 0; n < frame.palette_fades.size(); ++n) {
        const PaletteFadeDraw& fade = frame.palette_fades[n];
        for (int row = fade.row; row < std::min(fade.row + fade.rows, kPaletteRows); ++row) {
            frame.row_fades[size_t(row)] = int16_t(n + 1);
        }
    }
    for (int row = 0; row < kPaletteRows; ++row) {
        const int fade = frame.row_fades[size_t(row)];
        if (fade > 0 && (!strips[row / (kPaletteRows / 2)] ||
                         !holds_fade(frame.palette_fades[size_t(fade - 1)], row, frame.palettes.data() + row * 16))) {
            frame.row_fades[size_t(row)] = 0;
        }
    }
}

void FIPaletteFade(const void* fade_unit, int row, int rows, const void* from, const void* to, unsigned blend)
{
    using namespace frame_interpolation;
    PaletteFadeDraw& fade = g_game_frames[g_building].palette_fades.emplace_back();
    fade.owner = fade_unit;
    fade.generation = generation_of(fade_unit);
    fade.row = row;
    fade.rows = std::clamp(rows, 0, 16);
    fade.blend = blend;
    std::memcpy(fade.from.data(), from, size_t(fade.rows) * 16 * sizeof(uint16_t));
    std::memcpy(fade.to.data(), to, size_t(fade.rows) * 16 * sizeof(uint16_t));
}

}  // extern "C"
