#include "game_platform/frame_interpolation/internal.h"

namespace frame_interpolation {

// A pickup's gem (kind 0 zenny, 1 weapon energy) or the two strips of a life energy pickup (kind 2), as
// DrawPulsingShapes draws it. A piece is made polygon first, since the shapes at a place draw last made first.
void make_pulsing(const PulsingPass& pass, const View& view, const uint32_t* words, bool exact, int item,
                  std::vector<Shape>& shapes)
{
    const Camera& camera = pass.camera;
    const int shift = camera.map_scale_shift;
    const int16_t place[4] = {int16_t(int(int16_t(words[1])) << shift), int16_t(int(int16_t(words[1] >> 16)) << shift),
                              int16_t(int(int16_t(words[2])) << shift), 0};
    int32_t middle[3];
    gte_point(view, place, middle);
    if (middle[2] > pass.draw_distance || middle[2] < kNearestDepth) {
        return;
    }
    uint32_t screen;
    ProjectScreenPoint(middle[0], middle[1], middle[2], camera.h, camera.center_x, camera.center_y, &screen);
    const uint32_t color_index = (words[0] & 0xFF00) >> 8;
    const uint32_t size = (words[0] >> 16) << (shift + 8);
    const uint32_t kind = words[0] & 0xFF;
    if (!on_screen(screen) || kind > 2) {
        return;
    }
    const int16_t angles[4] = {int16_t(words[3]), int16_t(words[3] >> 16), int16_t(words[4]), int16_t(words[4] >> 16)};
    MATRIX shape{};
    rot_matrix_zyx(angles, shape);
    for (auto& row : shape.rotation) {
        for (int16_t& value : row) {
            value = int16_t(uint32_t(int32_t(value)) * size >> 12);
        }
    }
    const View shape_view = object_in_view(view, shape, place);
    const auto* vertices = reinterpret_cast<const int16_t*>(g_pulsingShapeVertices[kind]);
    const auto* colors = reinterpret_cast<const uint8_t*>(g_pulsingShapeColors) + color_index * 8;
    GteProjector chip(shape_view, camera);
    // `step` of 32 around from the first color to the second and back, in the pass's whole numbers
    auto pulse = [&](uint32_t phase, int corner) {
        uint32_t step = (phase + uint32_t(corner) * 8) & 31;
        const uint8_t* from = colors;
        const uint8_t* to = colors + 4;
        if (step >= 16) {
            step -= 16;
            std::swap(from, to);
        }
        return ((uint32_t(from[2]) + ((uint32_t(to[2]) - uint32_t(from[2])) * step >> 4)) << 16) |
               ((uint32_t(from[1]) + ((uint32_t(to[1]) - uint32_t(from[1])) * step >> 4)) << 8) |
               (uint32_t(from[0]) + ((uint32_t(to[0]) - uint32_t(from[0])) * step >> 4));
    };
    auto piece = [&](uint32_t code, const uint32_t* corner_colors, const GtePoint* corners, int count, int at) {
        Shape& shape = new_shape(shapes, std::max(at, 1), item, count == 3 ? 6 : 8);
        uint32_t* p = shape.packet;
        for (int i = 0; i < count; ++i) {
            p[1 + 2 * i] = corner_colors[i];
            p[2 + 2 * i] = corners[i].screen;
        }
        p[1] |= code;
        float_corners(shape, exact, {corners, size_t(count)});
        new_shape(shapes, std::max(at, 1), item, 1).packet[1] = game_display::kDrawingMode | kDither;
    };
    auto last_three = [&](GtePoint* corners) {
        std::copy_n(chip.points, 3, corners);
    };
    uint32_t pulsed[4];
    if (kind != 2) {
        for (int side = 0; side < 4; ++side) {
            for (int c = 0; c < 4; ++c) {
                pulsed[c] = pulse(uint32_t(int(pass.frame_counter) + (side << 4)), c);
            }
            const int next = (side + 1) & 3, after = (side + 2) & 3;
            chip.project(vertices + 4 * 0);
            chip.project(vertices + 4 * (next + 1));
            chip.project(vertices + 4 * (after + 1));
            GtePoint corners[4];
            last_three(corners);
            piece((kPolygon | kShaded | kSeeThrough) << 24, pulsed + 1, corners, 3, average_three(chip));
            if (kind == 0) {
                chip.project(vertices + 4 * (next + 5));
                last_three(corners);
                chip.project(vertices + 4 * (after + 5));
                corners[3] = chip.points[2];
                piece((kPolygon | kFourCorners | kShaded | kSeeThrough) << 24, pulsed, corners, 4,
                      chip.average_place());
                chip.project(vertices + 4 * 9);
            } else {
                chip.project(vertices + 4 * 5);
            }
            last_three(corners);
            piece((kPolygon | kShaded | kSeeThrough) << 24, pulsed, corners, 3, average_three(chip));
        }
    } else {
        for (int side = 0; side < 32; side += 16) {
            for (int c = 0; c < 4; ++c) {
                pulsed[c] = pulse(uint32_t(pass.frame_counter) + uint32_t(side), c);
            }
            const int first_corner = side / 2;
            chip.project(vertices + 4 * first_corner);
            chip.project(vertices + 4 * (first_corner + 1));
            chip.project(vertices + 4 * (first_corner + 2));
            for (int strip = 0; strip < 3; ++strip) {
                if (strip > 0) {
                    chip.project(vertices + 4 * (first_corner + 2 * strip + 2));
                }
                GtePoint corners[4];
                last_three(corners);
                chip.project(vertices + 4 * (first_corner + 2 * strip + 3));
                corners[3] = chip.points[2];
                // Each strip's colors start a corner further back
                const uint32_t turned[4] = {pulsed[(4 - strip) & 3], pulsed[(5 - strip) & 3], pulsed[(6 - strip) & 3],
                                            pulsed[(7 - strip) & 3]};
                piece((kPolygon | kFourCorners | kShaded | kSeeThrough) << 24, turned, corners, 4,
                      chip.average_place());
            }
        }
    }
}

// Its angles go the shorter way around; whole numbers, as the game keeps them
void pulsing_between(const uint32_t* before, const uint32_t* now, float t, uint32_t* out)
{
    std::copy_n(now, 5, out);
    auto whole16 = [](float value) { return uint32_t(uint16_t(int16_t(std::lround(value)))); };
    auto between_halves = [&](uint32_t a, uint32_t b, int shift_by) {
        const float from = float(int16_t(a >> shift_by)), to = float(int16_t(b >> shift_by));
        return from + (to - from) * t;
    };
    auto around_halves = [&](uint32_t a, uint32_t b, int shift_by) {
        const float from = float(int16_t(a >> shift_by)), to = float(int16_t(b >> shift_by));
        float way = std::fmod(to - from, 4096.0f);
        if (way > 2048) {
            way -= 4096;
        } else if (way < -2048) {
            way += 4096;
        }
        return from + way * t;
    };
    out[1] = whole16(between_halves(before[1], now[1], 0)) | whole16(between_halves(before[1], now[1], 16)) << 16;
    out[2] = (now[2] & 0xFFFF0000) | whole16(between_halves(before[2], now[2], 0));
    out[3] = whole16(around_halves(before[3], now[3], 0)) | whole16(around_halves(before[3], now[3], 16)) << 16;
    out[4] = (now[4] & 0xFFFF0000) | whole16(around_halves(before[4], now[4], 0));
    const float size_from = float((before[0] >> 16) & 0xFF), size_to = float((now[0] >> 16) & 0xFF);
    out[0] = (now[0] & 0xFF00FFFF) | (uint32_t(std::lround(size_from + (size_to - size_from) * t)) & 0xFF) << 16;
}

void make_pulsing_item(const GameFrame& frame, const PulsingDraw& draw, bool exact, bool moving, int item,
                       std::vector<Shape>& shapes)
{
    const PulsingPass& pass = frame.pulsing_passes[draw.pass];
    const uint32_t* words = frame.pulsing_words.data() + draw.words;
    View view = gte_view(pass.camera.turn, pass.camera.place, true);
    uint32_t shape_words[5];
    std::copy_n(words, 5, shape_words);
    if (!exact && moving) {
        const FrameCamera& smooth_camera = g_frames[1];
        if (smooth_camera.moves && same_camera(pass.camera, frame.cameras[1])) {
            View smooth{};
            std::memcpy(smooth.turn, smooth_camera.turn, sizeof(smooth.turn));
            std::memcpy(smooth.place, smooth_camera.models_place, sizeof(smooth.place));
            view = whole_view(smooth);
        }
        if (draw.before >= 0) {
            const GameFrame& before = g_game_frames[g_before];
            const uint32_t* earlier = before.pulsing_words.data() + before.pulsings[size_t(draw.before)].words;
            pulsing_between(earlier, words, g_progress, shape_words);
        }
    }
    make_pulsing(pass, view, shape_words, exact, item, shapes);
}

// In the order queued, when an object queued as many of a kind in both frames
void match_pulsings(GameFrame& now, const GameFrame& before)
{
    auto collect = [](const GameFrame& frame, std::vector<KeyedItem>& list) {
        list.clear();
        for (size_t i = 0; i < frame.pulsings.size(); ++i) {
            const PulsingDraw& draw = frame.pulsings[i];
            if (draw.owner) {
                const uint8_t kind = uint8_t(frame.pulsing_words[draw.words] & 0xFF);
                list.push_back({{draw.owner, draw.generation, kind}, int(i)});
            }
        }
    };
    static std::vector<KeyedItem> earlier, later;
    collect(before, earlier);
    collect(now, later);
    each_key(earlier, later, [&now](std::span<const KeyedItem> items, std::span<const KeyedItem> found) {
        if (found.size() != items.size()) {
            return;
        }
        for (size_t n = 0; n < items.size(); ++n) {
            now.pulsings[size_t(items[n].item)].before = found[n].item;
        }
    });
}

void end_pulsing(GameFrame& frame, const void* packets)
{
    if (!frame.pulsing_open) {
        return;
    }
    frame.pulsing_open = false;
    PulsingDraw& draw = frame.pulsings.back();
    draw.end = std::max(draw.first, static_cast<const uint8_t*>(packets));
    frame.turns[draw.turn].end = effect_queue_end();
    add_item(frame, ItemKind::kPulsing, frame.pulsings.size() - 1, nullptr, draw.first, draw.end, -1,
             true);
}

}  // namespace frame_interpolation

extern "C" {

void BeginFIPulsingShapes(const void* first, const void* end)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    const auto* list = static_cast<const uint8_t*>(first);
    frame.pulsing_list = list;
    frame.pulsing_copy = frame.pulsing_words.size();
    const auto* words = static_cast<const uint32_t*>(first);
    const auto* last = static_cast<const uint32_t*>(end);
    if (last > words) {
        frame.pulsing_words.insert(frame.pulsing_words.end(), words, last);
    }
    PulsingPass pass{};
    pass.camera = current_camera();
    pass.draw_distance = int(g_drawDistance) * 4;
    pass.frame_counter = g_frameCounter;
    frame.pulsing_passes.push_back(pass);
}

void AddFIPulsingShape(const void* shape, const void* packets)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    end_pulsing(frame, packets);
    if (frame.pulsing_passes.empty()) {
        return;
    }
    const auto* at = static_cast<const uint8_t*>(shape);
    const auto* first = static_cast<const uint8_t*>(packets);
    PulsingDraw draw{frame.pulsing_passes.size() - 1, frame.pulsing_copy + size_t(at - frame.pulsing_list) / 4,
                     first, first};
    if (const ObjectTurn* turn = turn_of(frame, at, &ObjectTurn::pulse_first, &ObjectTurn::pulse_end)) {
        draw.owner = turn->owner;
        draw.generation = turn->generation;
    }
    // What the pass queues for the effect pass while it draws this shape (its glow) is the shape's owner's
    const auto* pulses = pulsing_shapes_end();
    draw.turn = frame.turns.size();
    frame.turns.push_back(ObjectTurn{draw.owner, draw.generation, effect_queue_end(), nullptr, pulses, pulses});
    frame.pulsings.push_back(draw);
    frame.pulsing_open = true;
}

void EndFIPulsingShapes(const void* packets)
{
    using namespace frame_interpolation;
    end_pulsing(g_game_frames[g_building], packets);
}

}  // extern "C"
