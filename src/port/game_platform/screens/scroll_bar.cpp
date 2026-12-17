#include "game_platform/screens/scroll_bar.h"

#include "game_platform/files/game_data.h"
#include "game_platform/drawing/game_display.h"
#include "game_platform/game_prefix.h"

#include <algorithm>
#include <array>
#include <vector>
extern "C" {
#include "libgpu.h"
#include "packet_tags.h"
}

namespace scroll_bar {
namespace {

constexpr uint32_t rgb(int red, int green, int blue)
{
    return uint32_t(red) | uint32_t(green) << 8 | uint32_t(blue) << 16;
}

// The image is on the sub-screen's texture page 7 (u 240 to 255, v 16 to 55, palette 0x7F53), which other
// screens reuse, so its pixels are taken from the files that put it there and drawn as boxes of color.
constexpr uint32_t kSeeThroughPixel = 0xFFFFFFFF;
using ImageRow = std::array<uint32_t, 16>;
std::array<ImageRow, 40> g_image;
bool g_loaded = false, g_tried = false;
// Without the image, a dim track and a lit thumb
constexpr uint32_t kTrack = rgb(65, 106, 98), kThumb = rgb(123, 82, 98);

void load()
{
    std::vector<uint16_t> image, palette;
    g_tried = true;
    if (!game_data::video_memory_of("COMMON/SUBSCN.BIN", 508, 16, 4, 40, image) ||
        !game_data::video_memory_of("COMMON/GAME.BIN", 304, 509, 16, 1, palette)) {
        return;
    }
    auto channel = [](uint16_t color, int shift) {
        const uint32_t level = (color >> shift) & 31;
        return level << 3 | level >> 2;
    };
    for (size_t v = 0; v < g_image.size(); ++v) {
        for (size_t u = 0; u < 16; ++u) {
            const uint16_t color = palette[(image[v * 4 + u / 4] >> (u % 4 * 4)) & 15];
            g_image[v][u] =
                color == 0 ? kSeeThroughPixel : channel(color, 0) | channel(color, 5) << 8 | channel(color, 10) << 16;
        }
    }
    g_loaded = true;
}

// One row of the image's pixels, `height` tall, as a box for each run of one color
void band(const AddExactBox& add_box, const uint32_t* pixels, int columns, float x, float y, float height)
{
    for (int c = 0; c < columns;) {
        int run = 1;
        while (c + run < columns && pixels[c + run] == pixels[c]) {
            ++run;
        }
        if (pixels[c] != kSeeThroughPixel) {
            add_box(x + float(c), y, float(run), height, pixels[c]);
        }
        c += run;
    }
}

// Some of the image's rows and columns, alike rows together
void block(const AddExactBox& add_box, size_t first_row, size_t rows, size_t first_column, int columns, int x, int y)
{
    for (size_t r = first_row; r < first_row + rows;) {
        const uint32_t* const pixels = g_image[r].data() + first_column;
        size_t same = 1;
        while (r + same < first_row + rows &&
               std::equal(pixels, pixels + columns, g_image[r + same].data() + first_column)) {
            ++same;
        }
        band(add_box, pixels, columns, float(x), float(y + int(r - first_row)), float(same));
        r += same;
    }
}

// The track with its ends, then the thumb, between `mark(true)` and `mark(false)`
void draw_parts(const AddExactBox& add_box, int x, int top, int height, float thumb_y, int thumb, int arrow,
                const std::function<void(bool begins)>& mark)
{
    const int span = height - 32;
    if (!g_tried) {
        load();
    }
    if (!g_loaded) {
        add_box(float(x), float(top), 8, float(height), kTrack);
        mark(true);
        add_box(float(x + 3), thumb_y, 2, float(thumb), kThumb);
        mark(false);
        return;
    }
    block(add_box, 0, 16, 0, 8, x, top);
    band(add_box, g_image[16].data(), 8, float(x), float(top + 16), float(span));
    block(add_box, 24, 16, 0, 8, x, top + 16 + span);
    if (arrow < 0) {
        block(add_box, 0, 8, 8, 8, x, top + 8);
    } else if (arrow > 0) {
        block(add_box, 8, 8, 8, 8, x, top + 16 + span);
    }
    mark(true);
    band(add_box, g_image[16].data() + 8, 7, float(x), thumb_y, float(thumb));
    mark(false);
}

}  // namespace

void draw(const AddBox& add_box, int x, int top, int height, int rows, int shown, int first_shown, int arrow,
          int moved, const AddMarker& add_marker)
{
    const int span = height - 32;
    const int thumb = (shown * span + rows - 1) / rows;
    const int thumb_y = top + 16 + first_shown * span / (3 * rows);
    const bool slides = moved != 0 && add_marker;
    const int lower = (top + 16 + (first_shown - moved) * span / (3 * rows) - thumb_y) * 16;
    draw_parts(
        [&](float box_x, float box_y, float width, float box_height, uint32_t color) {
            add_box(int(box_x), int(box_y), int(width), int(box_height), color);
        },
        x, top, height, float(thumb_y), thumb, arrow, [&](bool begins) {
            if (slides) {
                add_marker(begins, begins ? lower : 0);
            }
        });
}

void draw_exact(const AddExactBox& add_box, int x, int top, int height, int rows, int shown, float first_shown,
                int arrow)
{
    const int span = height - 32;
    const int thumb = rows > 0 ? (std::min(shown, rows) * span + rows - 1) / rows : 0;
    const float thumb_y = float(top + 16) + (rows > 0 ? first_shown * float(span) / float(rows) : 0.0f);
    draw_parts(add_box, x, top, height, thumb_y, thumb, arrow, [](bool) {});
}

}  // namespace scroll_bar

extern "C" void DrawListScrollBar(uint32_t* layer, int x, int top, int height, int rows, int shown, int first_shown,
                                  int arrow, int moved)
{
    uint32_t*& free = g_nextPacket;
    uint32_t* first = nullptr;
    uint32_t* last = nullptr;
    auto chain = [&](uint32_t* packet) {
        if (last) {
            setaddr(last, PACKET_LINK(packet));
        } else {
            first = packet;
        }
        last = packet;
    };
    scroll_bar::draw(
        [&](int box_x, int box_y, int width, int box_height, uint32_t color) {
            uint32_t* const packet = free;
            free += 4;
            setlen(packet, 3);
            packet[1] = ps1_gpu::kRectangle << 24 | color;
            packet[2] = uint32_t(uint16_t(box_x)) | uint32_t(uint16_t(box_y)) << 16;
            packet[3] = uint32_t(width) | uint32_t(box_height) << 16;
            chain(packet);
        },
        x, top, height, rows, shown, first_shown, arrow, moved,
        [&](bool begins, int lower) {
            uint32_t* const packet = free;
            free += 2;
            setlen(packet, 1);
            packet[1] = begins ? game_display::kSlideBegin | uint16_t(lower) : game_display::kSlideEnd;
            chain(packet);
        });
    if (first) {
        addPrims(layer, first, last);
    }
}
