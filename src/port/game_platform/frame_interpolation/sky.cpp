#include "game_platform/frame_interpolation/internal.h"

#include "flag_names.h"
extern "C" {
#include "background_layer_drawing.h"
}

namespace frame_interpolation {

// Float corners so the sky scrolls by fractions of a pixel
void add_layer_sprite(const LayerDraw& d, double x, double y, uint32_t tile, bool exact, int item,
                      std::vector<Shape>& shapes)
{
    Shape& shape = new_shape(shapes, -1, item, 4);
    uint32_t* p = shape.packet;
    p[1] = (d.color & 0xFFFFFF) | uint32_t(d.semi_transparent) << 25 | (kRectangle | kTextured) << 24;
    p[2] = uint32_t(int(std::floor(y))) << 16 | uint16_t(int(std::floor(x)));
    p[3] = tile + (uint32_t(d.texture_page) << 14);
    p[4] = 0x200020;
    if (!exact) {
        shape.floats = true;
        shape.x[0] = float(x);
        shape.y[0] = float(y);
    }
}

void add_layer_quad(const LayerDraw& d, const double* x, const double* y, uint32_t tile, bool exact, int item,
                    std::vector<Shape>& shapes)
{
    Shape& shape = new_shape(shapes, -1, item, 9);
    uint32_t* p = shape.packet;
    p[1] = (d.color & 0xFFFFFF) | uint32_t(d.semi_transparent) << 25 | (kPolygon | kFourCorners | kTextured) << 24;
    p[3] = (uint32_t(d.texture_page) << 14) + tile;
    p[5] = (uint32_t(d.blend_mode) << 5 | d.tpage) << 16 | ((tile + 31) & 0xFFFF);
    p[7] = tile + 0x1F00;
    p[9] = tile + 0x1F1F;
    shape.floats = !exact;
    for (int i = 0; i < 4; ++i) {
        if (exact) {
            p[2 + 2 * i] = uint32_t(int(y[i])) << 16 | uint16_t(int(x[i]));
        } else {
            shape.x[i] = float(x[i]);
            shape.y[i] = float(y[i]);
        }
    }
}

// As DrawFlatBackgroundLayer and DrawCurvedBackgroundLayer draw it, with as many columns past the PS1's sides as the
// screen reaches
void make_layer(const LayerDraw& d, bool exact, double sx, double sy, double target_y, int item,
                std::vector<Shape>& shapes)
{
    const int columns = d.columns, rows = d.rows;
    if (columns <= 0 || rows <= 0 || !d.tiles) {
        return;
    }
    const int extra = (d.extra_width + 31) / 32;
    const double right_edge = kFrameWidth + d.extra_width;
    // The scroll's C quotient and remainder by 32, which the drawers take
    const double quotient_x = std::trunc(sx / 32), remainder_x = sx - 32 * quotient_x;
    const double quotient_y = std::trunc(sy / 32), remainder_y = sy - 32 * quotient_y;
    const int first_column = ((int(quotient_x) - extra) % columns + columns) % columns;
    if (!d.curved) {
        Shape& mode = new_shape(shapes, -1, item, 1);
        mode.packet[1] = (uint32_t(d.blend_mode) << 5 | game_display::kDrawingMode | kDither) | d.tpage;
        int row = int(quotient_y);
        for (double y = -remainder_y; y < kFrameHeight; y += 32) {
            int column = first_column;
            for (double x = -remainder_x - extra * 32; x < right_edge; x += 32) {
                const uint32_t tile = d.tiles[row * columns + column];
                if (tile & 0xFFFF) {
                    add_layer_sprite(d, x, y, tile, exact, item, shapes);
                }
                if (++column >= columns) {
                    column = 0;
                }
            }
            if (++row >= rows) {
                row = 0;
            }
        }
        return;
    }
    const double lift = exact ? double(int(target_y) >> 5) : target_y / 32;
    const double straight_row_shift = sy - d.height - lift - 120;
    // Where a corner at x lies, for the row whose top is at y, `below` its height under that top
    auto bent = [&](double x, double y, double below) {
        const double yy = y + straight_row_shift + below;
        if (!exact) {
            return y + below + yy * (x - 160) * (x - 160) * 7 / double(1 << 21);
        }
        const int distance = int(x) - 160;
        const uint32_t bend = uint32_t(distance * distance);
        return y + below + double(int32_t(uint32_t(int(yy)) * bend * 7u) >> 21);
    };
    // In widescreen the layer bends farther past the PS1's sides, so rows go on until the screen's corners are covered
    // (CURVED_LAYER_SIDE_Y, CurvedLayerFirstRow)
    auto side_y = [&](double y) {
        const double distance = 160 + d.extra_width;
        if (!exact) {
            return y + (y + straight_row_shift) * distance * distance * 7 / double(1 << 21);
        }
        return y + double((static_cast<long long>(int(y) + int(straight_row_shift)) * static_cast<long long>(distance) *
                           static_cast<long long>(distance) * 7) >> 21);
    };
    int row = int(quotient_y) - 1;
    double top = -32 - remainder_y;
    while (extra > 0 && side_y(top) > 0) {
        top -= 32;
        row = row > 0 ? row - 1 : rows - 1;
    }
    for (double y = top; y < kFrameHeight || (extra > 0 && side_y(y) < kFrameHeight); y += 32) {
        int column = first_column;
        const int row_start = row * columns;
        double x = -remainder_x - extra * 32;
        do {
            const uint32_t tile = d.tiles[row_start + column];
            if (tile & 0xFFFF) {
                const double xs[4] = {x, x + 32, x, x + 32};
                const double ys[4] = {bent(x, y, 0), bent(x + 32, y, 0), bent(x, y, 32), bent(x + 32, y, 32)};
                add_layer_quad(d, xs, ys, tile, exact, item, shapes);
            }
            if (++column >= columns) {
                column = 0;
            }
            x += 32;
        } while (x < right_edge);
        if (++row >= rows) {
            row = 0;
        }
    }
}

// Between the frame before's and the frame drawn's, the shorter way around where the layer repeats
void layer_between(const GameFrame& frame, const LayerDraw& d, double& sx, double& sy, double& target_y)
{
    sx = d.x / 65536.0;
    sy = d.smooth_y / 65536.0;
    target_y = d.camera_target_y;
    if (g_progress >= 1 || frame.cut[1]) {
        return;
    }
    for (const LayerDraw& earlier : g_game_frames[g_before].layers) {
        if (earlier.layer != d.layer) {
            continue;
        }
        const double period = 32.0 * d.columns * 65536.0, back = 1 - g_progress;
        double moved = double(d.x) - double(earlier.x);
        if (period > 0) {
            moved -= period * std::round(moved / period);
        }
        sx = (double(d.x) - moved * back) / 65536.0;
        sy = (double(d.smooth_y) + (double(earlier.smooth_y) - double(d.smooth_y)) * back) / 65536.0;
        target_y = d.camera_target_y + (earlier.camera_target_y - d.camera_target_y) * back;
        return;
    }
}

// As Rainbow_Draw draws it, 24 arcs of 3 dark bands that take light away, then 5 bright bands that add it. An arc is
// drawn while its inner edge starts within the screen.
void make_rainbow_item(const GameFrame& frame, const RainbowDraw& draw, bool exact, bool moving, int item,
                       std::vector<Shape>& shapes)
{
    const bool smooth = !exact && moving;
    int player_height = draw.player_height;
    double x, y, radius;
    if (!smooth) {
        MATRIX matrix{};
        std::copy_n(draw.camera.turn, 9, &matrix.rotation[0][0]);
        const int32_t place[3] = {draw.place[0], draw.place[1], draw.place[2]};
        int32_t turned[3];
        apply_matrix_lv(matrix, place, turned);
        const int32_t seen[3] = {turned[0] + draw.camera.place[0], turned[1] + draw.camera.place[1],
                                 turned[2] + draw.camera.place[2]};
        if (seen[2] <= 0) {
            return;
        }
        const uint32_t scale = uint32_t(0x1800000 / seen[2]);
        x = (int32_t(scale * uint32_t(seen[0])) >> 16) + 160;
        y = (int32_t(scale * uint32_t(seen[1])) >> 16) - (player_height >> 5) + 120;
        radius = int32_t(scale * 200000u) >> 16;
    } else {
        const View view = frame_view(frame, draw.camera, draw.first, gte_view(draw.camera.turn, draw.camera.place,
                                                                                 false));
        if (draw.before >= 0) {
            player_height =
                go_between(g_game_frames[g_before].rainbows[size_t(draw.before)].player_height, player_height);
        }
        double seen[3];
        for (int i = 0; i < 3; ++i) {
            seen[i] = double(view.turn[3 * i]) * draw.place[0] + double(view.turn[3 * i + 1]) * draw.place[1] +
                      double(view.turn[3 * i + 2]) * draw.place[2] + double(view.place[i]);
        }
        if (seen[2] <= 0) {
            return;
        }
        x = seen[0] * 384 / seen[2] + 160;
        y = seen[1] * 384 / seen[2] - (player_height >> 5) + 120;
        radius = 384.0 * 200000 / seen[2];
    }
    // A point of an arc's edge, the game's whole pixels or exact ones
    auto edge = [&](int angle, double r, double& px, double& py) {
        const int16_t sine = g_sinTable64[angle], cosine = g_cosTable64[angle];
        if (!smooth) {
            px = int16_t((int32_t(uint32_t(sine) * uint32_t(int32_t(r))) >> 12) + int32_t(x));
            py = int16_t((int32_t(uint32_t(cosine) * uint32_t(int32_t(r))) >> 12) + int32_t(y));
        } else {
            px = sine * r / 4096 + x;
            py = cosine * r / 4096 + y;
        }
    };
    auto mode = [&](uint32_t word) { new_shape(shapes, -1, item, 1).packet[1] = word; };
    auto quad = [&](const double* px, const double* py, uint32_t first_color, uint32_t second_color,
                    uint32_t third_color, uint32_t fourth_color) {
        Shape& shape = new_shape(shapes, -1, item, 8);
        uint32_t* p = shape.packet;
        p[1] = first_color | (kPolygon | kFourCorners | kShaded | kSeeThrough) << 24;
        p[3] = second_color;
        p[5] = third_color;
        p[7] = fourth_color;
        shape.floats = smooth;
        for (int i = 0; i < 4; ++i) {
            if (!smooth) {
                p[2 + 2 * i] = uint32_t(uint16_t(int32_t(px[i]))) | uint32_t(int32_t(py[i])) << 16;
            } else {
                shape.x[i] = float(px[i]);
                shape.y[i] = float(py[i]);
            }
        }
    };
    // One arc's bands from the inner edge out. The band's colors are the next arc's and this arc's.
    auto arc = [&](int segment, int angle, int bands, const int16_t* widths, const uint32_t* colors, int per_color) {
        double px[4], py[4];
        edge(angle - 1, radius, px[0], py[0]);
        edge(angle, radius, px[1], py[1]);
        const uint32_t* next = colors + g_rainbowSegmentColors[segment + 1] * per_color;
        const uint32_t* own = colors + g_rainbowSegmentColors[segment] * per_color;
        double band_radius = radius;
        for (int band = bands - 1; band >= 0; --band) {
            band_radius += widths[band];
            edge(angle - 1, band_radius, px[2], py[2]);
            edge(angle, band_radius, px[3], py[3]);
            quad(px, py, next[band + 1], own[band + 1], next[band], own[band]);
            px[0] = px[2];
            py[0] = py[2];
            px[1] = px[3];
            py[1] = py[3];
        }
    };
    uint32_t drawn = 0;
    mode(game_display::kDrawingMode | kDither | kSubtractBlend);
    for (int segment = 23, angle = 21; segment >= 0; --segment, ++angle) {
        double start_x, start_y, end_x, end_y;
        edge(angle - 1, radius, start_x, start_y);
        if (start_y < -8 || start_y > 256 || start_x < -16 - draw.extra_width) {
            continue;
        }
        edge(angle, radius, end_x, end_y);
        if (end_x > 336 + draw.extra_width) {
            continue;
        }
        drawn |= 1u << segment;
        arc(segment, angle, 3, g_rainbowDarkBandWidths, &g_rainbowDarkColors[0].c[0], 4);
    }
    mode(game_display::kDrawingMode | kDither | kAddBlend);
    for (int segment = 23, angle = 21; segment >= 0; --segment, ++angle) {
        if (drawn >> segment & 1) {
            arc(segment, angle, 5, g_rainbowBrightBandWidths, &g_rainbowBrightColors[0].c[0], 6);
        }
    }
}

// As DrawBackgroundGradient draws it, in bands 32 lines tall from the band the line `y` picks down to the screen's
// bottom or the table's end. Exact corners are narrowed for widescreen whatever their size.
void make_gradient_item(const GameFrame& frame, const GradientDraw& draw, bool exact, bool moving, int item,
                        std::vector<Shape>& shapes)
{
    double y = draw.y;
    if (!exact && moving && draw.before >= 0 && !frame.cut[1]) {
        const GradientDraw& earlier = g_game_frames[g_before].gradients[size_t(draw.before)];
        y = draw.y + (earlier.y - draw.y) * double(1 - g_progress);
    }
    const bool smooth = y != std::floor(y);
    const int band = int(y / 32);
    const uint32_t* colors = draw.colors + band * 2;
    int before = band < 0 ? -band * 2 : 0;  // black bands before the table, as DrawBackgroundGradient draws them
    const float left = smooth ? float(-draw.extra_width) : 0;
    const float right = float(smooth ? kFrameWidth + draw.extra_width : kFrameWidth);
    for (double top = -(y - 32.0 * band); top < kFrameHeight; top += 32) {
        const uint32_t color = before-- > 0 ? 0 : *colors;
        ++colors;
        if (int32_t(color) < 0) {
            break;
        }
        const uint32_t bottom_color = before-- > 0 ? 0 : *colors;
        ++colors;
        Shape& shape = new_shape(shapes, -1, item, 8);
        uint32_t* p = shape.packet;
        p[1] = (color & 0xFFFFFF) | (kPolygon | kFourCorners | kShaded) << 24;
        p[3] = color;
        p[5] = bottom_color;
        p[7] = bottom_color;
        if (!smooth) {
            const int whole_top = int(top);
            p[2] = uint32_t(whole_top) << 16;
            p[4] = uint32_t(whole_top) << 16 | kFrameWidth;
            p[6] = uint32_t(whole_top + 32) << 16;
            p[8] = uint32_t(whole_top + 32) << 16 | kFrameWidth;
            continue;
        }
        const float corners[8] = {left, float(top), right, float(top), left, float(top + 32), right, float(top + 32)};
        shape.floats = true;
        for (int i = 0; i < 4; ++i) {
            shape.x[i] = corners[2 * i];
            shape.y[i] = corners[2 * i + 1];
        }
    }
}

}  // namespace frame_interpolation

extern "C" {

void BeginFIBackgroundLayer(const void* layer)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    const auto* game = static_cast<const BackgroundLayer*>(layer);
    LayerDraw d{};
    d.layer = layer;
    d.curved = (game->style & 2) != 0;
    d.x = game->cur.x.value;
    d.y = game->cur.y.value;
    d.height = game->height;
    d.columns = game->columns;
    d.rows = game->rows;
    d.texture_page = game->texturePage;
    d.tpage = game->tpage;
    d.color = game->colorData.color;
    d.semi_transparent = game->semiTransparent;
    d.blend_mode = game->blendMode;
    d.tiles = game->tiles;
    d.camera_target_y = g_cameraState.target.y;
    d.extra_width = g_screenExtraWidth;
    d.smooth_y = d.y;
    // DrawBackgroundLayers puts such a layer at its projected point's whole y, then wraps it by its rows
    const LastStoredPoint& point = g_last_stored_point;
    if ((game->flags & BACKGROUND_LAYER_UPDATED) && !(game->style & BACKGROUND_LAYER_OWN_SCROLL) && point.exact &&
        game->rows > 0) {
        const int whole = int16_t(point.position >> 16);
        const int64_t off = int64_t(d.y) - (int64_t(game->height - 120 + whole) << 16);
        if (off % (int64_t(game->rows) << 21) == 0) {
            d.smooth_y = d.y + int32_t(std::lround((double(point.y) - whole) * 65536.0));
        }
    }
    frame.layers.push_back(d);
    frame.layer_first = next_packet();
}

void EndFIBackgroundLayer(void)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    if (!frame.layer_first || frame.layers.empty()) {
        return;
    }
    add_item(frame, ItemKind::kLayer, frame.layers.size() - 1, frame.layers.back().layer, frame.layer_first,
             next_packet(), -1, true);
    frame.layer_first = nullptr;
}

void BeginFIGradient(const void* colors, int y)
{
    using namespace frame_interpolation;
    GradientDraw& draw = begin_draw(g_game_frames[g_building].gradients, colors);
    draw.colors = static_cast<const uint32_t*>(colors);
    draw.y = y;
    draw.extra_width = g_screenExtraWidth;
}

void BeginFIRainbow(const void* rainbow, const void* place, int player_height)
{
    using namespace frame_interpolation;
    RainbowDraw& draw = begin_draw(g_game_frames[g_building].rainbows, rainbow);
    std::memcpy(draw.place, place, sizeof(draw.place));
    draw.player_height = player_height;
    draw.extra_width = g_screenExtraWidth;
}

void EndFIRainbow(void)
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].rainbows, ItemKind::kRainbow);
}

void EndFIGradient(void)
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].gradients, ItemKind::kGradient);
}

}  // extern "C"
