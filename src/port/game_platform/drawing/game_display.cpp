// The game's drawing as the renderer's shapes and calls, with the remade shapes between frames.
#include "game_platform/drawing/game_display.h"
#include "game_platform/drawing/frame_drawing.h"
#include "game_platform/drawing/frame_hooks.h"

#include "game_platform/debug/crash_report.h"
#include "game_platform/debug/drawing_report.h"
#include "game_platform/game_prefix.h"
#include "game_platform/text/game_text.h"
#include "game_platform/frame_interpolation/frame_interpolation.h"
#include "game_platform/drawing/ps1_gpu.h"
#include "game_platform/drawing/packet_memory.h"
#include "game_platform/drawing/map_tile.h"
#include "game_platform/text/message_text.h"
#include "game_platform/objects.h"
#include "game_platform/screens/ui_screens.h"
#include "platform/log_file.h"
#include "platform/portable_math.h"
#include "renderer/game_renderer.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <limits>
#include <memory>
#include <numeric>
#include <bitset>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

extern "C" {
#include "map_render_settings.h"
#include "camera_orbit.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state_views.h"
#include "packet_tags.h"
#include "draw_buffer_setup.h"
#include "gpu_primitives.h"
#include "main_game_loop.h"
#include "main_video.h"
#include "render_functions.h"
#include "runtime_startup.h"
#include "scene_event_helpers.h"
#include "screen_fades.h"
#include "map_render_state.h"
#include "map_tile_work.h"
}

#include "game_platform/game_objects.h"

namespace game_display {

GameRenderer* g_renderer = nullptr;
renderer::List g_calls;
uint32_t g_draw_mode = kDrawingMode;
uint32_t g_effective_mode = kDrawingMode;
int g_drawing_offset_x = 0, g_drawing_offset_y = 0;
float g_narrow = 1.0f;
int g_narrow_to = 1, g_narrow_of = 1;
bool g_screen_overlay = false;
int g_screen_side = 0;
float g_frame_left = 0, g_frame_width = kFrameWidth;
float g_offset_x = 0, g_offset_y = 0;
int g_frame_top = 0;
int g_frame_height = kFrameHeight;
bool g_frame_cleared = false;
bool g_frames_between = false;
float g_frame_progress = 1;
uint32_t g_frames = 2;
bool g_whole_pixel_corners = false;
bool g_depth_test = true;
bool g_smooth_fog = true;
bool g_cut_colors = false;
bool g_flat_textures = false;
SceneShapes g_scene_shapes = SceneShapes::kRemade;
std::set<uint32_t> g_fog_palettes;
bool g_area_fog = false;
float g_fog_color[3] = {}, g_fog_strengths[8] = {};
drawing_report::FrameNotes* g_notes = nullptr;
int g_noted_item = -1;
const void* g_noted_turn = nullptr;
std::string g_noted_writer;
drawing_report::Counts g_counts;

}  // namespace game_display

using namespace game_display;
using namespace ps1_gpu;

namespace {

bool g_fingerprints = false;
uint64_t g_frame_fingerprint = 0;
std::string g_calls_path;
// The drawing area given last, for a packet that sets only its lower right corner
renderer::Rect g_area{0, 0, 1024, 512};
// The 3D is drawn in two parts, the solid shapes in the game's order with the depth test, then the see-through shapes.
// A shadow is drawn onto the solid surface under it, since the floor often comes after it.
renderer::List g_see_through_3d;
renderer::List* g_into = &g_calls;  // where the shape being drawn is written
int g_scene_place = -1;  // the place in the 3D ordering table being drawn, -1 outside it
uint32_t g_place_sent = renderer::kNoTablePlace;  // the place last given to the renderer
bool g_solid_part = false;
bool g_3d_begun = false;  // whether this frame's 3D has started, which clears the depths
size_t g_3d_call = 0;  // where the 3D's start is among the calls

float g_slide_y = 0;    // how far the frame's 2D lies from its game frame's, down, between kSlideBegin and kSlideEnd
float g_slide_x = 0;    // and right, between kShiftBegin and kSlideEnd
bool g_drawing_again = false;  // drawn for a frame before this one
bool g_restore_area = false;  // each frame after a game frame's first starts from what the area held before it
bool g_restore_pending = false;
// The calls of the last frame drawn, which the renderer draws from
std::shared_ptr<const renderer::List> g_last_frame = std::make_shared<renderer::List>();

// What the report says about the shape being drawn, after how it is drawn
std::string g_shape_note;

void report_drawn(const char* how, renderer::DepthSettings settings, bool kept, const float* screen, const float* depth,
                  size_t corners, int model = -1)
{
    if (kept) {
        ++g_counts.see_through_3d;
    } else if (g_scene_place >= 0) {
        ++g_counts.solid_3d;
    } else {
        ++g_counts.flat;
    }
    if (g_notes) {
        g_notes->drawn(how, settings, kept, screen, depth, corners, model);
        if (!g_shape_note.empty()) {
            g_notes->line(g_shape_note);
            g_shape_note.clear();
        }
    }
}

using frame_interpolation::TextureCoordinates;
using frame_hooks::FoggedPackets;
using frame_hooks::MadeCorners;
using frame_hooks::ScreenCorner;
using frame_hooks::StoredCorner;
using frame_hooks::find_packet;

// What the hooks noted for the frame being drawn
const frame_hooks::BuiltFrame* g_built = &frame_hooks::drawn();

// Which palettes g_fog_palettes holds, and whether it took one since the fog's color was measured
std::bitset<0x10000> g_fog_palettes_seen;
bool g_fog_palettes_changed = false;
const uint8_t* g_fog_table = nullptr;
// The owner marks of the frame being drawn, so that a shadow doesn't darken its caster's feet
std::unordered_map<const void*, int> g_owner_marks;
// The boxes the shadows of the frame's 3D fall through, once it has begun, and the side of the screen they were
// narrowed for (g_screen_side), -1 if they weren't
std::vector<renderer::Surface> g_shadow_columns;
int g_columns_narrowed = -1;
std::vector<int> g_model_marks;

// Characters and things the game places partly under the ground, which the PS1 draws over it since the ground comes
// first
struct ByGameOrder {
    int list;  // OBJECT_ACTORS, or OBJECT_MODELS for one of the stage's own models
    uint8_t stage;
    uint8_t type;  // its type in the stage's list
};
constexpr ByGameOrder kByGameOrder[] = {
    {OBJECT_ACTORS, 0x54, 0x0B},  // the ending's Servbot, a third of him under the grass
    {OBJECT_MODELS, 0x37, 0x40},  // Nino Ruins C's water key, its lower half under the floor
    {OBJECT_ACTORS, 0x25, 0x09},  // Tron in Pokte Village's scenes, behind a floor the game draws first
};
std::vector<bool> g_model_by_game_order;  // for each item of the frame drawn

// An item of the game frame drawn, asked for many times a frame. Its number always comes from the game frame's own
// lists.
const frame_interpolation::Item& item_at(int item)
{
    return frame_interpolation::items().data()[item];
}

// Anything but a model, the map or the sky. Its drawing modes come with its shapes.
bool effect_item(int item)
{
    using frame_interpolation::ItemKind;
    const ItemKind kind = item_at(item).kind;
    return kind != ItemKind::kModel && kind != ItemKind::kTile && kind != ItemKind::kPiece && kind != ItemKind::kLayer;
}

int model_item(int item)
{
    return item >= 0 && !effect_item(item) ? item : -1;
}

bool by_game_order(int model)
{
    return model >= 0 && size_t(model) < g_model_by_game_order.size() && g_model_by_game_order[size_t(model)];
}

// A model or a piece of the map, whose see-through polygons the game places by their corners as it does solid ones
bool surface_item(int item)
{
    using frame_interpolation::ItemKind;
    const ItemKind kind = item_at(item).kind;
    return (kind == ItemKind::kModel || kind == ItemKind::kTile || kind == ItemKind::kPiece) && !by_game_order(item);
}

// The items of the packets the walk meets, in its order, noted once a game frame
std::vector<std::pair<const uint32_t*, int>> g_walk_items;
size_t g_walk_next = 0;
const uint32_t* g_walk_packet = nullptr;
int g_walk_packet_item = -1;

void walk_to(const uint32_t* packet)
{
    g_walk_packet = packet;
    if (g_walk_next < g_walk_items.size() && g_walk_items[g_walk_next].first == packet) {
        g_walk_packet_item = g_walk_items[g_walk_next++].second;
    } else {
        g_walk_packet_item = frame_interpolation::item_of(packet);
    }
}

int item_for(const uint32_t* packet)
{
    return packet == g_walk_packet ? g_walk_packet_item : frame_interpolation::item_of(packet);
}

// The places of the 3D ordering table that hold packets, from the farthest on, noted once a game frame, so the walk
// goes from one straight to the next instead of through the empty places between them
std::vector<const uint32_t*> g_filled_places;
size_t g_filled_next = 0;

// The next place at or below `packet` in a 3D ordering table that holds packets or has remade shapes, or the table's
// first place
const uint32_t* next_place_to_draw(const uint32_t* packet, const uint32_t* table, int depths, int next_made)
{
    const size_t count = g_filled_places.size();
    const uint32_t* const* const filled = g_filled_places.data();
    while (g_filled_next < count && (filled[g_filled_next] > packet || filled[g_filled_next] < table ||
                                     filled[g_filled_next] >= table + depths)) {
        ++g_filled_next;
    }
    const uint32_t* const next_filled = g_filled_next < count ? filled[g_filled_next] : table;
    return std::min(packet, std::max(next_filled, table + std::max(next_made, 0)));
}

int model_of(const uint32_t* packet)
{
    return model_item(item_for(packet));
}

// A shape, or the drawing mode of an effect's arcs or the lock-on's arrows, which comes with their shapes
int made_item_of(const uint32_t* packet)
{
    if (g_scene_shapes == game_display::SceneShapes::kGame || g_scene_place < 0) {
        return -1;
    }
    const int item = item_for(packet);
    if (item < 0 || !item_at(item).made_here) {
        return -1;
    }
    const uint32_t code = packet[1] >> 24;
    return effect_item(item) || (code >= kPolygon && code < kLine) ? item : -1;
}

const FoggedPackets* fog_of(const uint32_t* packet)
{
    const auto& fogged = g_built->fogged;
    const auto* at = reinterpret_cast<const uint8_t*>(packet);
    const FoggedPackets* const first = fogged.data();
    const FoggedPackets* const next = std::upper_bound(
        first, first + fogged.size(), at, [](const uint8_t* p, const FoggedPackets& range) { return p < range.first; });
    if (next == first || at >= (next - 1)->end) {
        return nullptr;
    }
    return next - 1;
}

void give_fog_table()
{
    const uint8_t* const levels = reinterpret_cast<const uint8_t*>(g_mapFogLevels);
    if (levels != g_fog_table) {
        g_fog_table = levels;
        g_fog_palettes.clear();
        g_fog_palettes_seen.reset();
    }
    uint8_t steps[32] = {};
    for (int i = 0; levels && i < 32; ++i) {
        uint16_t step;
        std::memcpy(&step, levels + 4 * i, sizeof(step));
        steps[i] = uint8_t(std::min<uint16_t>(step, 7));
    }
    // The fog grows past the area's own view distance at the area's normal scale, not the one the map is drawn at now,
    // so a scene with a larger close-up scale doesn't turn the background to fog at the cut.
    int game_limit = g_drawDistance;
    const auto* area = reinterpret_cast<const MapRenderSettings*>(g_stageRenderSettings);
    g_area_fog = area && (area->fogColor[0] | area->fogColor[1] | area->fogColor[2]) != 0;
    if (area && area->scaleShift < 3 && area->drawDistances[area->scaleShift] > 0) {
        const int own = area->drawDistances[area->scaleShift];
        const int shift = int(g_mapScaleShift) - int(area->scaleShift);
        game_limit = shift >= 0 ? own << shift : own >> -shift;
    }
    g_renderer->set_fog(steps, g_mapScaleShift, game_limit,
                        FarthestViewDistance(std::max<int>(game_limit, g_drawDistance)));
}

// Measures the smooth fog's color and how far toward it each step goes, from the area's pre-faded palettes.
void measure_fog_color()
{
    struct PaletteColor {
        float copies[8][3];  // a palette color's red, green and blue (0-255) in each of its 8 copies
    };
    std::vector<PaletteColor> palette_colors;
    for (uint32_t palette : g_fog_palettes) {
        const int x = int(palette & 63) * 16, y = int(palette >> 6) & 511;
        for (int i = 0; i < 16 && x + 8 * 16 <= 1024; ++i) {
            if (g_renderer->uploaded_pixel(x + i, y) == 0) {
                continue;  // see-through
            }
            PaletteColor added;
            for (int k = 0; k < 8; ++k) {
                const uint16_t pixel = g_renderer->uploaded_pixel(x + 16 * k + i, y);
                for (int c = 0; c < 3; ++c) {
                    const int five = (pixel >> (5 * c)) & 31;
                    added.copies[k][c] = float(five << 3 | five >> 2);
                }
            }
            palette_colors.push_back(added);
        }
    }
    if (palette_colors.empty()) {
        return;
    }
    float color[3] = {}, strength[8] = {};
    for (const PaletteColor& palette_color : palette_colors) {
        for (int c = 0; c < 3; ++c) {
            color[c] += palette_color.copies[7][c] / float(palette_colors.size());
        }
    }
    for (int round = 0; round < 8; ++round) {
        for (int k = 1; k < 8; ++k) {
            double along = 0, length = 0;
            for (const PaletteColor& palette_color : palette_colors) {
                for (int c = 0; c < 3; ++c) {
                    const double toward = color[c] - palette_color.copies[0][c];
                    along += (palette_color.copies[k][c] - palette_color.copies[0][c]) * toward;
                    length += toward * toward;
                }
            }
            strength[k] = length > 0 ? float(std::clamp(along / length, 0.0, 1.0)) : 0.0f;
        }
        for (int c = 0; c < 3; ++c) {
            double sum = 0, weight = 0;
            for (const PaletteColor& palette_color : palette_colors) {
                for (int k = 1; k < 8; ++k) {
                    sum += strength[k] * (palette_color.copies[k][c] - (1 - strength[k]) * palette_color.copies[0][c]);
                    weight += double(strength[k]) * strength[k];
                }
            }
            if (weight > 0) {
                color[c] = float(std::clamp(sum / weight, 0.0, 255.0));
            }
        }
    }
    g_renderer->set_fog_color(color, strength);
    std::copy_n(color, 3, g_fog_color);
    std::copy_n(strength, 8, g_fog_strengths);
}

// Who cast a shadow, from what DrawShadows' hooks noted for the game's packet or from a remade shadow's item
const void* shadow_caster(const uint32_t* packet, const frame_interpolation::Shape* made)
{
    if (made) {
        return frame_interpolation::shadow_caster(made->item);
    }
    const void* const* caster = find_packet(g_built->shadow_casters, packet);
    return caster ? *caster : nullptr;
}

// A packet's owner mark, from the shadow it draws or the model it belongs to; 0 if it has no owner
int owner_mark(const void* caster, int model)
{
    if (caster) {
        const auto mark = g_owner_marks.find(caster);
        return mark != g_owner_marks.end() ? mark->second : 0;
    }
    return model >= 0 ? g_model_marks[size_t(model)] : 0;
}

// Casters that can be stood on get marks below kTakesNoShadow, so they take others' shadows as the map does
void give_owner_marks()
{
    g_owner_marks.clear();
    int platforms = 0, others = 0;
    auto give = [&](const void* caster) {
        if (g_owner_marks.count(caster)) {
            return;
        }
        const int no_shadow = int(renderer::kTakesNoShadow);
        if (g_built->platforms.count(caster) && platforms + 1 < no_shadow) {
            g_owner_marks.emplace(caster, ++platforms);
        } else if (others < no_shadow) {
            g_owner_marks.emplace(caster, no_shadow | others++);
        }
    };
    for (const auto& shadow : g_built->shadow_casters) {
        give(shadow.second);
    }
    for (const void* caster : g_built->high_casters) {
        give(caster);
    }
    g_model_marks.clear();
    g_model_by_game_order.clear();
    for (const frame_interpolation::Item& item : frame_interpolation::items()) {
        const auto mark = g_owner_marks.find(item.owner);
        g_model_marks.push_back(mark != g_owner_marks.end() ? mark->second : 0);
        bool by_game_order = false;
        int size = 0;
        if (item.kind == frame_interpolation::ItemKind::kModel) {
            const EntityBody* body = static_cast<const EntityBody*>(item.owner);
            const int list = ObjectList(item.owner, &size);
            if (list == OBJECT_ACTORS || (list == OBJECT_MODELS && (body->spawnFlags & SPAWN_STAGE_TYPE))) {
                for (const ByGameOrder& listed : kByGameOrder) {
                    by_game_order |=
                        listed.list == list && listed.stage == g_gameplayState.location.bytes.stage && listed.type == body->type;
                }
            }
        }
        g_model_by_game_order.push_back(by_game_order);
    }
}

// The corners the game made on the screen from its stored ones (HookCornersMadeOnScreen) follow them
void follow_stored_corners(uint32_t made_on_screen, size_t corners, const float* from, float* to, float* distances)
{
    int a = -1, b = -1;
    float distance = 0;
    int stored = 0;
    for (size_t i = 0; i < corners; ++i) {
        if (!(made_on_screen >> i & 1)) {
            if (a < 0) {
                a = int(i);
            } else if (b < 0) {
                b = int(i);
            }
            distance += distances[i];
            ++stored;
        }
    }
    if (a < 0 || !made_on_screen) {
        return;
    }
    if (b < 0) {
        b = a;
    }
    // How far the new line reaches along the old one and across it, in lengths of the old line. With 1 stored corner,
    // or 2 at one place, the others only move with it.
    const float bx = from[2 * b] - from[2 * a], by = from[2 * b + 1] - from[2 * a + 1];
    const float cx = to[2 * b] - to[2 * a], cy = to[2 * b + 1] - to[2 * a + 1];
    const float apart = bx * bx + by * by;
    const float along = apart > 0 ? (cx * bx + cy * by) / apart : 1;
    const float across = apart > 0 ? (cy * bx - cx * by) / apart : 0;
    for (size_t i = 0; i < corners; ++i) {
        if (made_on_screen >> i & 1) {
            const float px = from[2 * i] - from[2 * a], py = from[2 * i + 1] - from[2 * a + 1];
            to[2 * i] = to[2 * a] + along * px - across * py;
            to[2 * i + 1] = to[2 * a + 1] + across * px + along * py;
            distances[i] = distance / float(stored);
        }
    }
}

// The corners in `follow`, which the game made on the screen or which lie behind the camera, follow where the other
// corners lie
void place_following_corners(const uint32_t* packet, size_t corners, size_t stride, uint32_t follow,
                             ScreenCorner* found)
{
    float whole[8], fraction[8], distances[4];
    for (size_t i = 0; i < corners; ++i) {
        const bool stored = !(follow >> i & 1);
        whole[2 * i] = float(packet_x(packet[2 + stride * i]));
        whole[2 * i + 1] = float(packet_y(packet[2 + stride * i]));
        fraction[2 * i] = stored ? found[i].x : whole[2 * i];
        fraction[2 * i + 1] = stored ? found[i].y : whole[2 * i + 1];
        distances[i] = stored ? found[i].depth : 0;
    }
    follow_stored_corners(follow, corners, whole, fraction, distances);
    for (size_t i = 0; i < corners; ++i) {
        found[i] = {fraction[2 * i], fraction[2 * i + 1], distances[i]};
    }
}

// The stored point a corner follows, and for one made between two points the second and how far toward it
struct CornerSource {
    const StoredCorner* first = nullptr;
    const StoredCorner* second = nullptr;
    float toward_x = 0, toward_y = 0;
};

CornerSource corner_source(const uint32_t* corner, size_t i, const MadeCorners* noted)
{
    if (noted && (noted->from_point >> i & 1)) {
        const bool between = noted->between >> i & 1;
        return {&noted->from[i], between ? &noted->second[i] : nullptr, between ? noted->toward[i][0] : 0,
                between ? noted->toward[i][1] : 0};
    }
    const StoredCorner* const at = g_built->corners_at.find(corner);
    return {at && at->position == *corner ? at : nullptr};
}

// How far a whole-pixel corner moves between frames with its source
bool source_move(const uint32_t* packet, const CornerSource& source, float& dx, float& dy)
{
    if (!source.first || !frame_interpolation::corner_move(packet, source.first->point, dx, dy)) {
        return false;
    }
    float second_dx, second_dy;
    if (source.second) {
        if (!frame_interpolation::corner_move(packet, source.second->point, second_dx, second_dy)) {
            return false;
        }
        dx += (second_dx - dx) * source.toward_x;
        dy += (second_dy - dy) * source.toward_y;
    }
    return true;
}

// The same along the points' own paths, with the distance it ends at
bool source_path(const CornerSource& source, float& dx, float& dy, float& depth)
{
    if (!source.first || !frame_interpolation::corner_path(source.first->point, dx, dy, depth)) {
        return false;
    }
    float second_dx, second_dy, second_depth;
    if (source.second) {
        if (!frame_interpolation::corner_path(source.second->point, second_dx, second_dy, second_depth)) {
            return false;
        }
        dx += (second_dx - dx) * source.toward_x;
        dy += (second_dy - dy) * source.toward_y;
        depth += (second_depth - depth) * (source.toward_x + source.toward_y) / 2;
    }
    return true;
}

// Where the packet's corners really lie by the points stored this frame, with a bit in `behind` for each one behind
// the camera. The game cuts a corner between two points down to whole pixels, so any pixels past that it added.
bool corners_in_place(const uint32_t* packet, size_t corners, size_t stride, const MadeCorners* noted,
                      ScreenCorner* found, uint32_t& behind)
{
    bool any = false;
    behind = 0;
    for (size_t i = 0; i < corners; ++i) {
        if (noted && (noted->made >> i & 1)) {
            continue;
        }
        const uint32_t* const corner = packet + 2 + stride * i;
        const CornerSource source = corner_source(corner, i, noted);
        if (!source.first) {
            return false;
        }
        found[i] = source.first->corner;
        float whole_x = float(packet_x(source.first->position)), whole_y = float(packet_y(source.first->position));
        if (source.second) {
            const ScreenCorner& second = source.second->corner;
            found[i].x += (second.x - found[i].x) * source.toward_x;
            found[i].y += (second.y - found[i].y) * source.toward_y;
            found[i].depth = found[i].depth > 0 && second.depth > 0
                                 ? found[i].depth +
                                       (second.depth - found[i].depth) * (source.toward_x + source.toward_y) / 2
                                 : 0;
            whole_x += (float(packet_x(source.second->position)) - whole_x) * source.toward_x;
            whole_y += (float(packet_y(source.second->position)) - whole_y) * source.toward_y;
        }
        found[i].x += std::ceil(float(packet_x(*corner)) - whole_x);
        found[i].y += std::ceil(float(packet_y(*corner)) - whole_y);
        if (found[i].depth > 0) {
            any = true;
        } else {
            behind |= 1u << i;
        }
    }
    return any;
}

// Finds the fractions and distances of a 3D shape whose corners the game stored as whole pixels
bool find_fractions(const uint32_t* packet, size_t corners, size_t stride, const MadeCorners* noted,
                    ScreenCorner* found)
{
    uint32_t behind = 0;
    if (!corners_in_place(packet, corners, stride, noted, found, behind)) {
        return false;
    }
    if (const uint32_t follow = (noted ? noted->made : 0u) | behind) {
        place_following_corners(packet, corners, stride, follow, found);
    }
    return true;
}

void report_once(const char* what, uint32_t code)
{
    static std::set<uint32_t> reported;
    if (reported.insert(code).second) {
        SDL_Log("%s 0x%02X", what, code);
    }
}

renderer::Texture texture_of(uint32_t command)
{
    return !(command & kTextured)   ? renderer::Texture::kNone
           : (command & kRawTexture) ? renderer::Texture::kAsItIs
                                     : renderer::Texture::kShaded;
}

void send_table_place()
{
    const uint32_t place = g_scene_place >= 0 ? uint32_t(g_scene_place) : renderer::kNoTablePlace;
    if (place != g_place_sent) {
        g_into->table_place(place);
        g_place_sent = place;
    }
}

// The boxes the frame's shadows fall through go ahead of the solid 3D, so the renderer knows what lies in each.
// They are narrowed with the widescreen frame.
void add_shadow_columns()
{
    static std::vector<const void*> casters;
    frame_interpolation::shadow_columns(g_shadow_columns, casters);
    g_columns_narrowed = g_narrow != 1.0f && !g_screen_overlay ? g_screen_side : -1;
    for (size_t i = 0; i < g_shadow_columns.size(); ++i) {
        renderer::Surface& column = g_shadow_columns[i];
        column.caster = casters[i] ? uint32_t(owner_mark(casters[i], -1)) : 0;
        if (g_columns_narrowed >= 0) {
            column.middle[0] = narrowed(column.middle[0]);
            for (float* x : {&column.corner[0], &column.across[0], &column.down[0], &column.reach[0]}) {
                *x *= g_narrow;
            }
        }
        column.middle[0] += float(g_drawing_offset_x);
        column.middle[1] += float(g_drawing_offset_y);
    }
    if (!g_shadow_columns.empty()) {
        g_calls.surfaces(g_shadow_columns);
    }
}

// The frame's 3D starts at its first shape that needs depths, so a frame without any (a menu) doesn't clear them
void start_3d()
{
    if (g_3d_begun || !g_depth_test) {
        return;
    }
    g_3d_begun = true;
    g_solid_part = true;
    const int left = int(g_frame_left + g_offset_x);
    g_3d_call =
        g_calls.begin_3d({left & 0x3FF, g_frame_top & 0x1FF, int(g_frame_width) & 0x3FF, g_frame_height & 0x1FF});
    add_shadow_columns();
    g_place_sent = renderer::kNoTablePlace;
    send_table_place();
}

// The solid 3D keeps its places for what is drawn after it that reads them
void read_places()
{
    if (g_3d_begun) {
        g_calls.keep_places(g_3d_call);
    }
}

// Whether a textured polygon reads the frame it is drawn into (a 15-bit page there)
bool reads_frame(const uint32_t* packet, uint32_t code, size_t stride)
{
    if (code >= kLine || !(code & kTextured)) {
        return false;
    }
    const uint32_t page = packet[3 + stride] >> 16;
    const float page_x = float((page & 15) * 64), page_y = float(((page >> 4) & 1) * 256);
    const float frame_x = g_frame_left + g_offset_x;
    return ((page >> 7) & 3) == 2 && page_y == float(g_frame_top & 0x100) && page_x >= frame_x &&
           page_x < frame_x + g_frame_width;
}

// A textured shape that reads part of the frame it is drawn into, narrowed for widescreen by the amount moved, or by
// each corner's place for a lens.
bool frame_copy_texture(const uint32_t* packet, size_t corners, size_t stride, const float* screen,
                        TextureCoordinates* out, const TextureCoordinates* exact = nullptr)
{
    if (!reads_frame(packet, 0x24, stride)) {
        return false;
    }
    const uint32_t page = packet[3 + stride] >> 16;
    const float page_x = float((page & 15) * 64), page_y = float(((page >> 4) & 1) * 256);
    int moved_x = 0, moved_y = 0;
    bool same_move = !exact;
    for (size_t i = 0; i < corners && same_move; ++i) {
        const uint32_t texel = packet[3 + stride * i];
        const int x = int(screen[2 * i] + g_offset_x - page_x), y = int(screen[2 * i + 1] + g_offset_y - page_y);
        const int corner_x = int8_t(uint8_t(texel - uint32_t(x)));
        const int corner_y = int8_t(uint8_t((texel >> 8) - uint32_t(y)));
        same_move = i == 0 || (corner_x == moved_x && corner_y == moved_y);
        moved_x = corner_x;
        moved_y = corner_y;
    }
    for (size_t i = 0; i < corners; ++i) {
        if (same_move) {
            out[i] = {narrowed(screen[2 * i] + float(moved_x)) + g_offset_x - page_x,
                      screen[2 * i + 1] + float(moved_y) + g_offset_y - page_y};
        } else {
            // A lens reads the frame near where it draws. Places past the PS1's sides wrap in a byte, so the nearest
            // is taken.
            const uint32_t texel = packet[3 + stride * i];
            float u = exact ? exact[i].u : float(texel & 0xFF);
            if (!exact) {
                u += 256.0f * std::round((screen[2 * i] + g_offset_x - page_x - u) / 256.0f);
            }
            const float x =
                std::clamp(narrowed(page_x + u - g_offset_x), g_frame_left, g_frame_left + g_frame_width - 1);
            out[i] = {x + g_offset_x - page_x, exact ? exact[i].v : float((texel >> 8) & 0xFF)};
        }
    }
    return true;
}

// A textured shape also sets the chip's texture page
void note_texture_page(uint32_t page)
{
    g_effective_mode = kDrawingMode | (g_effective_mode & 0xFFF600) | (page & 0x9FF);
}

// The sky drawn before the frame's 3D waits with the depth buffer, and is drawn behind the solid 3D only where none of
// it shows
renderer::List g_sky;

bool behind_the_3d(frame_interpolation::ItemKind kind)
{
    using frame_interpolation::ItemKind;
    return kind == ItemKind::kGradient || kind == ItemKind::kLayer || kind == ItemKind::kStormBand ||
           kind == ItemKind::kRainbow || kind == ItemKind::kScrollingBackground;
}

// A textured shape reading the frame it is drawn into
bool reads_frame(const uint32_t* packet, uint32_t code)
{
    if (!(code & kTextured) || (code >= kLine && code < kRectangle)) {
        return false;
    }
    const uint32_t page = code < kLine ? packet[3 + layout_of(code).stride] >> 16 : g_effective_mode;
    const int x = int(page & 15) * 64, depth = int((page >> 7) & 3);
    const int width = depth == 0 ? 64 : depth == 1 ? 128 : 256;
    const int frame_x = int(g_frame_left + g_offset_x);
    return int((page >> 4) & 1) * 256 == (g_frame_top & 0x100) && x < frame_x + int(g_frame_width) &&
           x + width > frame_x;
}

// Draws the waiting sky now, in its place while the 3D hasn't begun, else behind what the solid 3D drew so far
void draw_waiting_sky()
{
    if (g_sky.empty()) {
        return;
    }
    if (g_notes) {
        g_notes->line(g_3d_begun ? "     the sky held back is drawn here, behind the solid 3D, only where none of it shows\n"
                                 : "     the sky held back is drawn here\n");
    }
    if (g_3d_begun) {
        read_places();
        g_into->behind_3d(true);
    }
    g_calls.append(g_sky);
    g_sky.erase();
    if (g_3d_begun) {
        g_into->behind_3d(false);
    }
}

// Nothing drawn before the 3D, reading the frame, or changing a texture or the drawing area passes the waiting sky
void wait_or_draw_sky(const uint32_t* packet)
{
    if (g_sky.empty()) {
        return;
    }
    const uint32_t code = packet[1] >> 24, marker = packet[1] & 0xFF000000;
    if (code == kSetDrawingMode || code == kSetTextureWindow || marker == kScreenOverlayBegin ||
        marker == kScreenOverlayEnd || marker == kScreenSideBegin || marker == kScreenSideEnd ||
        marker == game_display::kSlideBegin || marker == game_display::kSlideEnd ||
        marker == game_display::kShiftBegin || marker == game_display::kMinimapBegin ||
        marker == game_display::kMinimapEnd) {
        return;
    }
    if (is_shape(code) && (g_3d_begun || g_scene_place >= 0) && !reads_frame(packet, code)) {
        return;
    }
    draw_waiting_sky();
}

void draw_see_through_3d()
{
    if (!g_solid_part) {
        return;
    }
    g_solid_part = false;
    g_into->see_through_part();
    draw_waiting_sky();
    g_calls.append(g_see_through_3d);
    g_see_through_3d.erase();
}

// The shape written next is held back for the see-through part of the 3D, after its place
void hold_back()
{
    g_into = &g_see_through_3d;
    g_into->table_place(uint32_t(g_scene_place));
}

void stop_holding_back(uint32_t mode)
{
    g_into = &g_calls;
    g_effective_mode = mode;
}

void add_line_as_rectangle(const uint32_t* packet, uint32_t code, const float* screen, float distance,
                           renderer::DepthSettings depth)
{
    const bool shaded = code & kShaded, across = screen[1] == screen[3];
    const float left = narrowed(std::fmin(screen[0], screen[2])), right = narrowed(std::fmax(screen[0], screen[2]) + 1);
    const float top = std::fmin(screen[1], screen[3]), bottom = std::fmax(screen[1], screen[3]) + 1;
    const uint32_t start = packet[1] & 0xFFFFFF, finish = shaded ? packet[3] & 0xFFFFFF : start;
    const bool start_first = screen[0] < screen[2] || screen[1] < screen[3];  // the line starts at its left or top end
    const uint32_t near = start_first ? start : finish, far = start_first ? finish : start;
    renderer::Shape shape;
    shape.corner_count = 4;
    shape.blend = blend_of(code & kSeeThrough, g_effective_mode);
    shape.corners[0] = exact_corner(left, top, distance, near);
    shape.corners[1] = exact_corner(right, top, distance, shaded && across ? far : near);
    shape.corners[2] = exact_corner(left, bottom, distance, shaded && !across ? far : near);
    shape.corners[3] = exact_corner(right, bottom, distance, shaded ? far : near);
    shape.depth = depth;
    add_shape_call(shape);
}

// The last plain triangle drawn in 2D, whose outline may follow it
struct DrawnTriangle {
    uint32_t corners[3] = {};
    uint32_t shape = 0;  // its number among the shapes drawn
};
DrawnTriangle g_last_triangle;
uint32_t g_shapes_drawn = 0;

// A closed line through the corners of the triangle drawn just before it
bool outlines_last_triangle(const uint32_t* packet)
{
    if (g_last_triangle.shape + 1 != g_shapes_drawn || packet[5] != packet[2]) {
        return false;
    }
    for (int i = 0; i < 3; ++i) {
        const auto& corners = g_last_triangle.corners;
        if (std::find(std::begin(corners), std::end(corners), packet[2 + i]) == std::end(corners)) {
            return false;
        }
    }
    return packet[2] != packet[3] && packet[3] != packet[4] && packet[4] != packet[2];
}

// Whether a polygon is black and see-through half and half, which halves what is behind it. On a model that is a
// shadow.
bool is_flat_shadow(const uint32_t* packet, uint32_t code, size_t corners, size_t stride)
{
    if (code >= kLine || !(code & kSeeThrough) || (code & kRawTexture)) {
        return false;
    }
    const uint32_t mode = (code & kTextured) ? packet[3 + stride] >> 16 : g_effective_mode;
    if (((mode >> 5) & 3) != 0) {
        return false;
    }
    for (size_t i = 0; i < ((code & kShaded) ? corners : 1); ++i) {
        if ((packet[1 + stride * i] & 0xFFFFFF) != 0) {
            return false;
        }
    }
    return true;
}

struct PacketShape {
    PacketShape(const uint32_t* packet, uint32_t code, const frame_interpolation::Shape* made,
                const PacketLayout& layout);
    void note_exact_places() const;
    void place_corners();
    // A polygon or line whose corners are all stored 3D corners is drawn from their fractions and distances, with the
    // depth test
    void use_stored_fractions();
    // With precise corners, the report says why a 3D shape keeps the game's whole pixels, corner by corner
    void note_whole_pixels() const;
    // Between frames a shape made on the screen moves with the points it was made from, and one without them stays
    // where its frame put it
    void move_with_stored_points();
    // Between the game's frames, its 3D moves with the camera and a shadow with its caster. An object's shapes whose
    // stored corners all have paths of their own go along them.
    void move_with_camera();
    template <typename Draw> void held_back_if_kept(const Draw& draw) const;
    void draw_rectangle();
    void draw_polygon_or_line();
    void choose_depth_test();
    // Every polygon keeps the PS1's choice of triangles to leave out, by the chip's whole pixels. A 3D corner stops at
    // -1024 to 1023 as the geometry chip stops it, and a 2D one is written into 16 bits as the game writes it.
    uint32_t triangles_left_out() const;
    // A straight line narrowed for widescreen is drawn as the rectangle of its pixels, since its half-pixel ends don't
    // shrink
    void draw_straight_line();
    renderer::DepthSettings depth_settings() const;
    // The smooth fog takes over from the game's palette step, so the shape gets its unfaded palette back
    int fog_step() const;
    renderer::Shape renderer_shape(const renderer::DepthSettings& settings, int fog_step) const;
    void give_texture(renderer::Shape& shape, int fog_step, bool exact) const;

    const uint32_t* const packet;
    const uint32_t code;
    const frame_interpolation::Shape* const made;
    const void* const caster;
    const int model;
    const size_t corners, stride;
    const bool polyline, textured_polygon;
    const bool floats;
    const MadeCorners* const noted;
    const uint32_t made_on_screen;
    const bool in_scene;
    // See-through in the 3D, so held back for its see-through part
    const bool kept;
    // A 3D shape without a distance of its own gets that of its place in the ordering table
    const float table_distance;

    float screen[8] = {};
    float depth[4] = {1, 1, 1, 1};
    bool has_depth = false, slid = false, fractions = false, shifted = false;
    const char* moved_with = nullptr;
    renderer::DepthTest depth_test = renderer::kNoDepthTest;
    bool flat_shadow = false, shadow = false, surface = false, by_order = false;
    uint32_t left_out = 0;
    bool narrow = false, flat_2d = false;
};

PacketShape::PacketShape(const uint32_t* packet, uint32_t code, const frame_interpolation::Shape* made,
                         const PacketLayout& layout)
    : packet(packet),
      code(code),
      made(made),
      caster(shadow_caster(packet, made)),
      model(made ? model_item(made->item) : model_of(packet)),
      corners(layout.corners),
      stride(layout.stride),
      polyline(layout.polyline),
      textured_polygon(code < kLine && (code & kTextured)),
      floats(made && made->floats),
      noted(floats ? nullptr : find_packet(g_built->corners_made_on_screen, packet)),
      made_on_screen(noted ? noted->made : 0),
      in_scene(g_depth_test && g_scene_place >= 0),
      kept(in_scene && (code & kSeeThrough)),
      table_distance(float(std::max(g_scene_place, 1) * 4))
{
}

void PacketShape::note_exact_places() const
{
    if (!g_notes || !made || !(made->floats || made->exact_texture)) {
        return;
    }
    float texture[8];
    for (size_t i = 0; made->exact_texture && i < corners; ++i) {
        texture[2 * i] = made->texture[i].u;
        texture[2 * i + 1] = made->texture[i].v;
    }
    g_notes->exact_places(corners, made->floats ? made->x : nullptr, made->y, made->distance,
                          made->exact_texture ? texture : nullptr);
}

void PacketShape::place_corners()
{
    if (!floats) {
        for (size_t i = 0; i < corners; ++i) {
            const uint32_t xy = packet[2 + stride * i];
            screen[2 * i] = float(packet_x(xy));
            screen[2 * i + 1] = float(packet_y(xy));
        }
    } else {
        has_depth = code < kLine;
        for (size_t i = 0; i < corners; ++i) {
            screen[2 * i] = made->x[i];
            screen[2 * i + 1] = made->y[i];
            depth[i] = made->distance[i];
            has_depth = has_depth && depth[i] > 0 && depth[i] <= std::numeric_limits<float>::max();
        }
        if (!has_depth) {
            depth[0] = depth[1] = depth[2] = depth[3] = 1;
        }
        // For the PS1's wobbling 3D the corners go on the game's whole pixels, rounded down as the chip does, before
        // they are narrowed, and are still sent as floats.
        if (g_whole_pixel_corners && (has_depth || g_scene_place >= 0)) {
            for (size_t i = 0; i < corners; ++i) {
                screen[2 * i] = std::floor(screen[2 * i]);
                screen[2 * i + 1] = std::floor(screen[2 * i + 1]);
            }
        }
    }
    slid = g_slide_x != 0 || g_slide_y != 0;
    for (size_t i = 0; slid && i < corners; ++i) {
        screen[2 * i] += g_slide_x;
        screen[2 * i + 1] += g_slide_y;
    }
    // A shape with distances of its own takes part in the depth test. A see-through one only tests, as the game's
    // own do.
    if (has_depth && g_depth_test) {
        depth_test = (code & kSeeThrough) ? renderer::kDepthTestOnly : renderer::kDepthTest;
    }
}

void PacketShape::use_stored_fractions()
{
    if (floats || code >= kRectangle || g_whole_pixel_corners) {
        return;
    }
    ScreenCorner found[4];
    if (!find_fractions(packet, corners, stride, noted, found)) {
        return;
    }
    fractions = true;
    // Outside the 3D ordering table it shows over the scene, as the game orders it
    depth_test = !g_depth_test || g_scene_place < 0 ? renderer::kNoDepthTest
                 : (code & kSeeThrough)             ? renderer::kDepthTestOnly
                                                    : renderer::kDepthTest;
    for (size_t i = 0; i < corners; ++i) {
        screen[2 * i] = found[i].x;
        screen[2 * i + 1] = found[i].y;
        depth[i] = found[i].depth;
    }
}

void PacketShape::note_whole_pixels() const
{
    if (!g_notes || fractions || floats || made || g_scene_place < 0 || code >= kRectangle || g_whole_pixel_corners) {
        return;
    }
    const auto& stored = g_built->corners_at;
    std::string& text = g_shape_note;
    text = "     kept at whole pixels:";
    for (size_t i = 0; i < corners; ++i) {
        const StoredCorner* const at = stored.find(packet + 2 + stride * i);
        text += i ? "," : "";
        text += " corner " + std::to_string(i) +
                ((made_on_screen >> i & 1) ? " made on the screen"
                 : noted && (noted->from_point >> i & 1)
                     ? (noted->from[i].corner.depth > 0 ? " made from an exact point"
                                                         : " made from a point behind the camera")
                 : !at ? " has no exact point stored at its place"
                 : at->position != packet[2 + stride * i]
                     ? " has the point for (" + std::to_string(packet_x(at->position)) + ", " +
                           std::to_string(packet_y(at->position)) + ") stored there"
                 : at->corner.depth <= 0 ? " lies behind the camera"
                                         : " has its exact point");
    }
    text += "\n";
}

void PacketShape::move_with_stored_points()
{
    if (fractions || floats || made || g_screen_overlay || g_screen_side != 0 || slid) {
        return;
    }
    float shift[8] = {};
    uint32_t known = 0;
    bool stored = false;
    for (size_t i = 0; model < 0 && !caster && i < corners; ++i) {
        if (made_on_screen >> i & 1) {
            continue;
        }
        const CornerSource source = corner_source(packet + 2 + stride * i, i, noted);
        stored = stored || source.first;
        if (source_move(packet, source, shift[2 * i], shift[2 * i + 1])) {
            known |= 1u << i;
        }
    }
    if (known != 0) {
        moved_with = "moved with the points its object stored";
        if (made_on_screen) {
            float along[8], distances[4] = {};
            for (size_t i = 0; i < 2 * corners; ++i) {
                along[i] = screen[i] + shift[i];
            }
            follow_stored_corners(made_on_screen, corners, screen, along, distances);
            for (size_t i = 0; i < 2 * corners; ++i) {
                shift[i] = along[i] - screen[i];
            }
        }
    } else if (g_notes && !stored && g_scene_place >= 0 && model < 0 && !caster &&
               (code < kLine ? (code & kSeeThrough) != 0 : code < kRectangle)) {
        g_shape_note += game_display::fixed_on_screen(packet)
                            ? "     between frames it stays where its frame put it, fixed on the screen as the game "
                              "lays it out\n"
                            : "     between frames it stays where its frame put it, with no stored point and no "
                              "screen mark\n";
    }
    // With the PS1's whole-pixel corners a corner moved without a point of its own goes to the nearest whole pixel
    for (size_t i = 0; i < 2 * corners; ++i) {
        shift[i] = g_whole_pixel_corners ? std::round(shift[i]) : shift[i];
        screen[i] += shift[i];
    }
    shifted = std::any_of(shift, shift + 2 * corners, [](float s) { return s != 0; });
}

void PacketShape::move_with_camera()
{
    if (!(has_depth || fractions) || made) {
        return;
    }
    bool own_paths = fractions && !caster && model < 0;
    float along[8], along_depth[4];
    for (size_t i = 0; i < corners && own_paths; ++i) {
        float dx = 0, dy = 0;
        if (!(made_on_screen >> i & 1)) {
            own_paths = source_path(corner_source(packet + 2 + stride * i, i, noted), dx, dy, along_depth[i]);
        }
        along[2 * i] = screen[2 * i] + dx;
        along[2 * i + 1] = screen[2 * i + 1] + dy;
    }
    if (own_paths) {
        follow_stored_corners(made_on_screen, corners, screen, along, along_depth);
        std::copy_n(along, 2 * corners, screen);
        std::copy_n(along_depth, corners, depth);
    } else if (const frame_interpolation::PointMove* move = frame_interpolation::point_move(packet, model, caster)) {
        float moved[8], moved_depth[4];
        bool all = true;
        for (size_t i = 0; i < corners && all; ++i) {
            moved[2 * i] = screen[2 * i];
            moved[2 * i + 1] = screen[2 * i + 1];
            moved_depth[i] = depth[i];
            all = move->apply(moved[2 * i], moved[2 * i + 1], moved_depth[i]);
        }
        if (all) {
            std::copy_n(moved, 2 * corners, screen);
            std::copy_n(moved_depth, corners, depth);
        }
    }
}

template <typename Draw> void PacketShape::held_back_if_kept(const Draw& draw) const
{
    const uint32_t mode = g_effective_mode;
    if (kept) {
        hold_back();
    }
    draw();
    if (kept) {
        stop_holding_back(mode);
    }
}

void PacketShape::draw_rectangle()
{
    const int side = rectangle_side(code);
    const int width = side == 0 ? int16_t(packet[(code & kTextured) ? 4 : 3]) : side;
    renderer::DepthSettings settings{in_scene && !kept ? renderer::kDepthTest : renderer::kNoDepthTest};
    settings.whole_pixels = !floats && !slid && !shifted;
    settings.drawing_order = kept;
    held_back_if_kept([&] {
        add_rectangle(packet + 1, screen[0], screen[1], code, floats || slid || shifted, in_scene ? table_distance : 1,
                      settings);
    });
    const char* how = floats ? "at its exact corner"
                      : slid ? "between its places in the two frames"
                      : shifted ? moved_with
                      : narrows(screen[0], screen[0] + float(width))
                          ? "narrowed for widescreen, as a four-cornered shape"
                          : "at whole pixels";
    report_drawn(how, settings, kept, screen, depth, 1);
}

void PacketShape::draw_polygon_or_line()
{
    choose_depth_test();
    left_out = code < kLine ? triangles_left_out() : 0;
    if (left_out == (corners == 4 ? 3u : 1u)) {
        ++g_counts.left_out;
        if (g_notes) {
            g_notes->line("     left out, as the PS1 leaves out triangles this large\n");
        }
        return;
    }
    if (left_out == 1) {
        screen[0] = screen[2];
        screen[1] = screen[3];
        depth[0] = depth[1];
    } else if (left_out == 2) {
        screen[6] = screen[4];
        screen[7] = screen[5];
        depth[3] = depth[2];
    }
    float left = screen[0], right = screen[0];
    for (size_t i = 1; i < corners; ++i) {
        left = std::min(left, screen[2 * i]);
        right = std::max(right, screen[2 * i]);
    }
    // The 3D is narrowed whatever its size, since a piece of floor next to the camera reaches past both sides of the
    // frame and would part from its neighbors.
    narrow = (floats || fractions) && code < kLine ? g_narrow != 1.0f && !g_screen_overlay : narrows(left, right);
    flat_2d = !floats && !fractions && !made && !in_scene && depth_test == renderer::kNoDepthTest;
    if (flat_2d && polyline && corners == 4 && !(code & (kShaded | kSeeThrough)) && outlines_last_triangle(packet) &&
        add_triangle_outline(screen, packet[1], narrow, false)) {
        report_drawn("as the outline of the triangle before it", renderer::DepthSettings{}, false, screen, depth, 3);
        return;
    }
    if (narrow && code >= kLine && !polyline && !floats && (screen[0] == screen[2] || screen[1] == screen[3])) {
        draw_straight_line();
        return;
    }
    renderer::DepthSettings settings = depth_settings();
    const bool too_high = caster && made && frame_interpolation::shadow_too_high(made->item);
    if (too_high && !settings.on_surface) {
        ++g_counts.left_out;
        if (g_notes) {
            g_notes->line("     left out, as the game skips this shadow for its height and it shows only on surfaces\n");
        }
        return;
    }
    const int step = fog_step();
    settings.fog = step >= 0;
    held_back_if_kept([&] { add_shape_call(renderer_shape(settings, step)); });
    if (!kept && textured_polygon) {
        note_texture_page(packet[3 + stride] >> 16);
    }
    if (flat_2d && (code & ~kShaded) == kPolygon) {
        g_last_triangle = {{packet[2], packet[2 + stride], packet[2 + 2 * stride]}, g_shapes_drawn};
    }
    g_counts.shadows += kept && shadow;
    report_drawn(too_high                  ? "onto the surfaces under it, a shadow the game skips for its height"
                 : settings.on_surface     ? "onto the surface under it"
                 : floats                  ? "from its exact corners"
                 : fractions               ? "smoothly, from the corners the game stored"
                 : slid                    ? "between its places in the two frames"
                 : shifted                 ? moved_with
                 : narrow                  ? "narrowed for widescreen"
                                           : "at whole pixels",
                 settings, kept, screen, depth, corners, model);
}

void PacketShape::choose_depth_test()
{
    const bool own_distance = has_depth || fractions;
    flat_shadow = model >= 0 && is_flat_shadow(packet, code, corners, stride);
    shadow = flat_shadow || caster;
    // See-through polygons of the map and the models lie by true depth, except in a plane they share with others of
    // theirs, where the game's order decides
    surface = kept && !shadow && code < kLine && own_distance && model >= 0 && surface_item(model) &&
              !(made && (made->shared_plane[0] | made->shared_plane[1]));
    by_order = kept && !shadow && !surface;
    // A model's flat shadow is tested as the model's other polygons are
    if (flat_shadow && depth_test == renderer::kDepthTestOnly) {
        depth_test = renderer::kDepthTest;
    }
    // See-through lines in the PS1 order, so they don't draw in front of things the game draws after them
    if (by_order && code >= kLine) {
        depth_test = renderer::kNoDepthTest;
    }
    if (in_scene && !own_distance) {
        for (size_t i = 0; i < corners; ++i) {
            depth[i] = table_distance;
        }
    }
    if (in_scene && depth_test == renderer::kNoDepthTest && !by_order && (!own_distance || kept)) {
        depth_test = renderer::kDepthTest;
    }
    if (depth_test == renderer::kDepthTest && !kept && by_game_order(model)) {
        depth_test = renderer::kDepthAlways;
    }
}

uint32_t PacketShape::triangles_left_out() const
{
    if (!floats) {
        return TrianglesLeftOut(packet + 2, corners, stride);
    }
    if (made->left_out >= 0) {
        return uint32_t(made->left_out);
    }
    const bool in_3d = has_depth || g_scene_place >= 0;
    const float low = in_3d ? -1024.0f : -32768.0f, high = in_3d ? 1023.0f : 32767.0f;
    auto pixel = [low, high](float value) {
        return uint16_t(value >= high ? int(high) : value > low ? int(std::floor(value)) : int(low));
    };
    uint32_t chip[4];
    for (size_t i = 0; i < corners; ++i) {
        chip[i] = pixel(screen[2 * i]) | uint32_t(pixel(screen[2 * i + 1])) << 16;
    }
    return TrianglesLeftOut(chip, corners, 1);
}

void PacketShape::draw_straight_line()
{
    renderer::DepthSettings settings{depth_test};
    settings.whole_pixels = true;
    settings.drawing_order = by_order;
    held_back_if_kept([&] { add_line_as_rectangle(packet, code, screen, depth[0], settings); });
    report_drawn("narrowed for widescreen, as the rectangle of its pixels", settings, kept, screen, depth, corners);
}

renderer::DepthSettings PacketShape::depth_settings() const
{
    renderer::DepthSettings settings{depth_test};
    settings.whole_pixels = !floats && !fractions && !slid && !shifted;
    settings.drawing_order = by_order;
    if (depth_test != renderer::kNoDepthTest) {
        const uint8_t* const decal = made ? &made->decal : find_packet(g_built->decals, packet);
        settings.decal = decal ? *decal : 0;
        settings.owner = uint8_t(by_order || surface ? 0 : owner_mark(caster, model));
        settings.once = flat_shadow;
    }
    if (made && depth_test == renderer::kDepthTest && !kept) {
        settings.shared_plane[0] = made->shared_plane[0];
        settings.shared_plane[1] = made->shared_plane[1];
    }
    // A shadow in 3D with distances lies on the first solid surfaces under its caster, over the half the PS1 keeps
    if (caster && depth_test == renderer::kDepthTestOnly && code < kLine && corners == 4 && (floats || fractions) &&
        g_3d_begun && (narrow ? g_screen_side : -1) == g_columns_narrowed) {
        const int item = made ? made->item : frame_interpolation::item_of(packet);
        const int column = frame_interpolation::shadow_column(item, made != nullptr);
        if (column >= 0 && size_t(column) < g_shadow_columns.size() && g_shadow_columns[size_t(column)].below > 0) {
            settings.on_surface = true;
            settings.surface = uint32_t(column);
            settings.left_out = uint8_t(left_out);
        }
    }
    return settings;
}

int PacketShape::fog_step() const
{
    int step = -1;
    bool map_fog = false;
    if (g_smooth_fog && code < kLine && (floats || fractions)) {
        if (made) {
            step = made->fog_step;
            map_fog = made->map_fog;
        } else if (const FoggedPackets* map = fog_of(packet)) {
            step = map->step;
            map_fog = true;
        } else if (model >= 0) {
            step = item_at(model).fog_step;
        }
    }
    if (step >= 0 && textured_polygon && map_fog) {
        const uint32_t palette = ((packet[3] >> 16) - uint32_t(step)) & 0xFFFF;
        if (!g_fog_palettes_seen[palette]) {
            g_fog_palettes_seen[palette] = true;
            g_fog_palettes.insert(palette);
            g_fog_palettes_changed = true;
        }
    }
    return g_area_fog ? step : -1;  // in an area without fog, drawn with the palette the game picked for its step
}

renderer::Shape PacketShape::renderer_shape(const renderer::DepthSettings& settings, int fog_step) const
{
    float across[4];
    for (size_t i = 0; i < corners; ++i) {
        across[i] = narrow ? narrowed(screen[2 * i]) : screen[2 * i];
    }
    renderer::Shape shape;
    shape.kind = code < kLine ? renderer::ShapeKind::kPolygon : renderer::ShapeKind::kLine;
    shape.corner_count = uint8_t(corners);
    const bool exact = floats || fractions || narrow || in_scene || slid || shifted;
    // A shape that reads the frame it is drawn into, outside the depth test, spreads what it reads evenly as the PS1
    // does, and without distances it can join the frame reads drawn in one go.
    const bool even = exact && fractions && depth_test == renderer::kNoDepthTest && reads_frame(packet, code, stride);
    for (size_t i = 0; i < corners; ++i) {
        const uint32_t color = i > 0 && (code & kShaded) ? packet[1 + stride * i] : packet[1];
        shape.corners[i] = exact ? exact_corner(across[i], screen[2 * i + 1], even ? 1.0f : depth[i], color)
                                 : whole_corner(position(across[i], screen[2 * i + 1]), color);
    }
    if (textured_polygon) {
        give_texture(shape, fog_step, exact);
    }
    shape.blend = blend_of(code & kSeeThrough, textured_polygon ? packet[3 + stride] >> 16 : g_effective_mode);
    if (exact) {
        shape.depth = settings;
    } else {
        shape.depth.whole_pixels = true;
    }
    return shape;
}

void PacketShape::give_texture(renderer::Shape& shape, int fog_step, bool exact) const
{
    shape.texture = texture_of(code);
    shape.page = uint16_t(packet[3 + stride] >> 16);
    shape.palette = uint16_t((packet[3] >> 16) - (fog_step >= 0 ? uint32_t(fog_step) : 0u));
    for (size_t i = 0; i < corners; ++i) {
        shape.corners[i].u = float(packet[3 + stride * i] & 0xFF);
        shape.corners[i].v = float((packet[3 + stride * i] >> 8) & 0xFF);
    }
    TextureCoordinates copied[4];
    bool given = false;
    if (exact && made && made->exact_texture) {
        std::copy_n(made->texture, corners, copied);
        if (narrow) {
            frame_copy_texture(packet, corners, stride, screen, copied, made->texture);
        }
        given = true;
    } else if (exact) {
        given = narrow && !floats && frame_copy_texture(packet, corners, stride, screen, copied);
    }
    for (size_t i = 0; given && i < corners; ++i) {
        shape.corners[i].u = copied[i].u;
        shape.corners[i].v = copied[i].v;
    }
}

void add_shape(const uint32_t* packet, uint32_t length, uint32_t code, const frame_interpolation::Shape* made = nullptr)
{
    ++g_shapes_drawn;
    g_shape_note.clear();
    const PacketLayout layout = layout_of(code);
    // A rectangle may be marked longer than it is, as screen tints mark 3 words as 4
    if (length != layout.length && !(code >= kRectangle && length > layout.length)) {
        report_once("A drawing packet has an unexpected length, command", code);
        ++g_counts.left_out;
        if (g_notes) {
            g_notes->line("     left out: its length doesn't match its command\n");
        }
        return;
    }
    PacketShape shape(packet, code, made, layout);
    shape.note_exact_places();
    shape.place_corners();
    shape.use_stored_fractions();
    shape.note_whole_pixels();
    shape.move_with_stored_points();
    shape.move_with_camera();
    if (shape.in_scene || shape.depth_test != renderer::kNoDepthTest) {
        start_3d();
    }
    if (code >= kRectangle) {
        shape.draw_rectangle();
    } else {
        shape.draw_polygon_or_line();
    }
}

void add_packet(const uint32_t* packet, uint32_t length)
{
    const uint32_t code = packet[1] >> 24;
    hud_ui::minimap_slide(packet, g_slide_x, g_slide_y);
    if (is_shape(code)) {
        add_shape(packet, length, code);
        return;
    }
    if (packet[1] == kScreenOverlayBegin || packet[1] == kScreenOverlayEnd) {
        g_screen_overlay = packet[1] == kScreenOverlayBegin;
        return;
    }
    if ((packet[1] & 0xFF000000) == kScreenSideBegin || packet[1] == kScreenSideEnd) {
        g_screen_side = (packet[1] & 0xFF000000) == kScreenSideBegin ? int(packet[1] & 3) : 0;
        return;
    }
    if ((packet[1] & 0xFF000000) == game_display::kSlideBegin || packet[1] == game_display::kSlideEnd) {
        const bool begins = (packet[1] & 0xFF000000) == game_display::kSlideBegin;
        g_slide_y = begins && g_frames_between ? float(int16_t(packet[1])) / 16 * (1 - g_frame_progress) : 0;
        g_slide_x = 0;
        return;
    }
    if ((packet[1] & 0xFF000000) == game_display::kMinimapBegin || packet[1] == game_display::kMinimapEnd) {
        hud_ui::minimap_marker(packet, length);
        g_slide_x = g_slide_y = 0;
        return;
    }
    if (packet[1] == game_display::kShiftBegin) {
        const bool between = g_frames_between && length >= 2;
        g_slide_x = between ? float(int16_t(packet[2])) / 16 * (1 - g_frame_progress) : 0;
        g_slide_y = between ? float(int16_t(packet[2] >> 16)) / 16 * (1 - g_frame_progress) : 0;
        return;
    }
    if ((packet[1] & 0xFF000000) == game_display::kUIMark) {
        ui_screens::draw(packet, length);
        return;
    }
    if ((packet[1] & 0xFF000000) == game_display::kMessageText) {
        message_text::draw(packet, length);
        return;
    }
    if ((packet[1] & 0xFF000000) == game_display::kTextLine && length >= kTextBorder) {
        static std::u16string characters;
        characters.clear();
        for (uint32_t i = kTextCharacters; i <= length; ++i) {
            characters.push_back(char16_t(packet[i]));
            characters.push_back(char16_t(packet[i] >> 16));
        }
        const uint32_t place = packet[kTextPlace];
        add_text(float(int16_t(place)) / kTextPixelSteps, float(int16_t(place >> 16)) / kTextPixelSteps,
                 packet[kTextStyle], packet[kTextColor], packet[kTextBorder], characters);
        return;
    }
    if ((packet[1] & 0xFF000000) == kScreenRipple && length >= 3) {
        // Over the whole frame, whatever the drawing area. The wave goes on smoothly between frames, a line a frame
        const int left = int(g_frame_left + g_offset_x);
        int position = int(packet[3] & 127) * 128;
        if (g_frames_between) {
            position -= int(std::lround((1 - g_frame_progress) * 128));
        }
        g_into->ripple({left & 0x3FF, g_frame_top & 0x1FF, int(g_frame_width) & 0x3FF, g_frame_height & 0x1FF},
                       packet[2], int(packet[1] & 0xFF), (packet[1] & SCREEN_RIPPLE_BY_FACTOR) != 0, position & 0x3FFF);
        return;
    }
    // The chip's copy from one place to another, after a flush of its texture cache (SetDrawMove). A copy that moves a
    // texture runs once a game frame, and a copy of the frame itself in every frame.
    if (code == kClearTextureCache && length >= 5 && (packet[2] >> 24) == kCopyRectangle) {
        const int from_x = int(packet[3] & 0x3FF), from_y = int(packet[3] >> 16 & 0x1FF);
        const int to_x = int(packet[4] & 0x3FF), to_y = int(packet[4] >> 16 & 0x1FF);
        const int width = int(packet[5] & 0xFFFF), height = int(packet[5] >> 16);
        const int frame_x = int(g_frame_left + g_offset_x);
        auto in_frame = [&](int x, int y) {
            return x < frame_x + int(g_frame_width) && x + width > frame_x && y < g_frame_top + g_frame_height &&
                   y + height > g_frame_top;
        };
        if ((!g_drawing_again || in_frame(to_x, to_y) || in_frame(from_x, from_y)) && width > 0 && height > 0) {
            add_copy(*g_into, from_x, from_y, width, height, to_x, to_y);
        }
        return;
    }
    switch (code) {
    case kSetDrawingMode:
    case kSetTextureWindow:  // the game never sets a texture window
    case kSetAreaTopLeft: {
        uint32_t area_corner = 0;
        for (uint32_t i = 1; i <= length; ++i) {
            const uint32_t command = packet[i] >> 24;
            if (command == kSetDrawingMode) {
                g_draw_mode = g_effective_mode = packet[i];
            } else if (command == kSetAreaTopLeft) {
                area_corner = packet[i];
            } else if (command == kSetAreaBottomRight && area_corner) {
                // The drawing area's corners, as the frame's 2D area, narrowed for widescreen
                const int x0 = area_corner_x(area_corner), y0 = area_corner_y(area_corner);
                const int x1 = area_corner_x(packet[i]), y1 = area_corner_y(packet[i]);
                float left = float(x0) - g_offset_x, right = float(x1 + 1) - g_offset_x;
                hud_ui::minimap_window(x0, x1, g_offset_x, left, right);
                add_frame_area(left, right, y0 - g_frame_top, y1 + 1 - y0);
                area_corner = 0;
            } else if (command == kSetAreaBottomRight) {
                // A lower right corner alone moves the area's right and bottom sides
                const renderer::Rect area{g_area.x, g_area.y, area_corner_x(packet[i]) - g_area.x + 1,
                                         area_corner_y(packet[i]) - g_area.y + 1};
                if (!(area == g_area)) {
                    g_area = area;
                    g_into->area(area);
                }
            } else if (command == kSetDrawingOffset) {
                set_drawing_offset(packet[i]);
            } else if (command == kSetMaskBit) {
                g_into->mask(packet[i] & 1);
            }
        }
        break;
    }
    case kSetAreaBottomRight:
    case kSetDrawingOffset:
    case kSetMaskBit:
        // The drawing offset and mask bit, which the minimap and RedrawLastFrame change
        for (uint32_t i = 1; i <= length; ++i) {
            if ((packet[i] >> 24) == kSetDrawingOffset) {
                const float x = float(int32_t(packet[i] << 21) >> 21);
                g_frame_left += g_offset_x - x;
                g_offset_x = x;
                g_offset_y = float(int32_t(packet[i] << 10) >> 21);
                set_drawing_offset(packet[i]);
            } else if ((packet[i] >> 24) == kSetMaskBit) {
                g_into->mask(packet[i] & 1);
            }
        }
        break;
    default:
        report_once("A drawing command of the game that isn't drawn:", code);
        break;
    }
}

void report_packet_start(const uint32_t* packet, uint32_t length)
{
    ++g_counts.packets;
    if (!g_notes) {
        return;
    }
    g_notes->packet(packet, length, g_scene_place, g_effective_mode);
    if (g_scene_place >= 0) {
        const void* const turn = frame_interpolation::writer_key(packet);
        if (turn != g_noted_turn) {
            g_noted_turn = turn;
            std::string writer = frame_interpolation::describe_writer(packet);
            if (!writer.empty() && writer != g_noted_writer) {
                g_notes->writer(writer);
            }
            g_noted_writer = std::move(writer);
        }
    }
}

void report_packet_words()
{
    if (g_notes) {
        g_notes->words();
    }
}

void note_item(int item)
{
    if (item != g_noted_item) {
        g_noted_item = item;
        const std::string about = frame_interpolation::describe_item(item);
        if (!about.empty()) {
            g_notes->item(about);
        }
    }
}

// The shapes remade for the frame being drawn, in drawing order. That is by place in the 3D ordering table from the
// farthest, and the last made first within a place, as the game's list draws its own.
std::vector<frame_interpolation::Shape> g_made;
std::vector<uint32_t> g_made_order;
std::vector<uint32_t> g_kept_shapes;  // the shapes drawn by their places, in the order made
std::vector<uint32_t> g_place_starts;  // for each place from the farthest, where its shapes start in g_made_order
size_t g_made_next = 0;  // in g_made_order, the first shape of the places not reached yet
size_t g_place_begin = 0, g_place_end = 0;  // the shapes of the place being drawn
// Each item's shapes of that place in a chain, in drawing order. An item keeps its first and last (places in
// g_made_order) and whether they are drawn, marked with the count of places begun.
uint64_t g_places_begun = 0;
std::vector<uint64_t> g_item_at_place, g_item_drawn;
std::vector<uint32_t> g_item_first, g_item_last, g_next_of_item;
constexpr uint32_t kNoShape = 0xFFFFFFFF;

// The shapes of the sky layers and of Sera's black hole, drawn where their first packet is, and those drawn so far
std::vector<const frame_interpolation::Shape*> g_made_layers;
std::vector<int> g_layers_drawn;

// The items whose packets the frame's list reaches. MegaMan's own table takes only his shapes within 512 places of
// his middle.
std::vector<uint8_t> g_items_reached;

// Goes through a game frame's list once, before its first frame is drawn, and notes what every frame of it needs
void note_list(const uint32_t* first)
{
    g_walk_items.clear();
    g_filled_places.clear();
    g_items_reached.assign(frame_interpolation::items().size(), 0);
    const uint32_t* const tables[2] = {SceneOrderingTable(0), SceneOrderingTable(1)};
    const int depths = SceneDepths();
    const uint32_t* packet = first;
    for (int places = 0; packet && places < kMostPackets; ++places) {
        const uint32_t* const next = linked_packet(packet);
        const uint32_t length = packet_length(packet);
        if (length) {
            const int item = frame_interpolation::item_of(packet);
            g_walk_items.emplace_back(packet, item);
            if (item >= 0) {
                g_items_reached[size_t(item)] = 1;
            }
        }
        // An empty place of a table leads to the place before it
        if (length || next != packet - 1) {
            for (const uint32_t* table : tables) {
                if (packet > table && packet < table + depths) {
                    g_filled_places.push_back(packet);
                }
            }
        }
        packet = next;
    }
}

bool drawn_at_first_packet(frame_interpolation::ItemKind kind)
{
    return kind == frame_interpolation::ItemKind::kLayer || kind == frame_interpolation::ItemKind::kBlackHole ||
           kind == frame_interpolation::ItemKind::kWorldMap || kind == frame_interpolation::ItemKind::kGradient ||
           kind == frame_interpolation::ItemKind::kStormBand || kind == frame_interpolation::ItemKind::kRainbow ||
           kind == frame_interpolation::ItemKind::kSpinningWipe ||
           kind == frame_interpolation::ItemKind::kScrollingBackground ||
           kind == frame_interpolation::ItemKind::kStarFlash || kind == frame_interpolation::ItemKind::kGlowTrail ||
           kind == frame_interpolation::ItemKind::kRipple;
}

void make_remade_shapes()
{
    g_made.clear();
    g_made_order.clear();
    g_made_next = g_place_begin = g_place_end = 0;
    ++g_places_begun;
    const size_t item_count = frame_interpolation::items().size();
    if (g_item_drawn.size() < item_count) {
        g_item_drawn.resize(item_count, 0);
        g_item_at_place.resize(item_count, 0);
        g_item_first.resize(item_count);
        g_item_last.resize(item_count);
    }
    g_made_layers.clear();
    g_layers_drawn.clear();
    if (g_scene_shapes == game_display::SceneShapes::kGame) {
        return;
    }
    // With the PS1's whole-pixel corners and no frames between game frames, shapes are made with the game's arithmetic.
    // Frames between game frames take exact numbers, or corners would jump a pixel at each game frame.
    const bool exact = g_scene_shapes == game_display::SceneShapes::kRemadeExact ||
                       (g_whole_pixel_corners && !g_frames_between);
    if (!exact) {
        frame_interpolation::make_game_places();
    }
    frame_interpolation::make_shapes(exact, g_made);
    if (!exact) {
        frame_interpolation::take_game_places(g_made);
    }
    // The sky and the black hole are drawn where their packets are, the rest of the 3D by its place in the ordering
    // table
    const frame_interpolation::Item* const items = frame_interpolation::items().data();
    auto in_sky = [&](const frame_interpolation::Shape& shape) {
        return drawn_at_first_packet(items[size_t(shape.item)].kind);
    };
    for (const frame_interpolation::Shape& shape : g_made) {
        if (in_sky(shape)) {
            g_made_layers.push_back(&shape);
        }
    }
    auto unseen_model = [&](const frame_interpolation::Shape& shape) {
        const frame_interpolation::Item& item = items[size_t(shape.item)];
        return item.kind == frame_interpolation::ItemKind::kModel && item.end > item.first &&
               size_t(shape.item) < g_items_reached.size() && !g_items_reached[size_t(shape.item)];
    };
    // The sky's shapes and those of models the list doesn't reach are left out of the order, not out of the list
    const frame_interpolation::Shape* const made = g_made.data();
    g_kept_shapes.clear();
    int lowest = std::numeric_limits<int>::max(), highest = std::numeric_limits<int>::min();
    for (uint32_t i = 0; i < uint32_t(g_made.size()); ++i) {
        if (!in_sky(made[i]) && !unseen_model(made[i])) {
            g_kept_shapes.push_back(i);
            lowest = std::min(lowest, made[i].place);
            highest = std::max(highest, made[i].place);
        }
    }
    const size_t count = g_kept_shapes.size();
    g_made_order.resize(count);
    if (count == 0) {
        return;
    }
    const uint32_t* const kept = g_kept_shapes.data();
    uint32_t* const order = g_made_order.data();
    if (int64_t(highest) - lowest > 0xFFFF) {
        std::copy(kept, kept + count, order);
        std::sort(order, order + count, [made](uint32_t a, uint32_t b) {
            return made[a].place != made[b].place ? made[a].place > made[b].place : a > b;
        });
        return;
    }
    // Each place's shapes counted, then each shape put at its place's next spot, going from the last made
    g_place_starts.assign(size_t(highest - lowest) + 1, 0);
    uint32_t* const starts = g_place_starts.data();
    for (size_t k = 0; k < count; ++k) {
        ++starts[highest - made[kept[k]].place];
    }
    uint32_t start = 0;
    for (size_t k = 0; k < g_place_starts.size(); ++k) {
        const uint32_t shapes = starts[k];
        starts[k] = start;
        start += shapes;
    }
    for (size_t k = count; k-- > 0;) {
        order[starts[highest - made[kept[k]].place]++] = kept[k];
    }
}

// A made shape, or the drawing mode that comes with an item's shapes
void add_made_shape(const frame_interpolation::Shape& shape)
{
    const uint32_t code = shape.packet[1] >> 24;
    if (is_shape(code)) {
        add_shape(shape.packet, shape.length, code, &shape);
    } else {
        add_packet(shape.packet, shape.length);
    }
}

void draw_made(const frame_interpolation::Shape& shape)
{
    wait_or_draw_sky(shape.packet);
    ++g_counts.packets;
    ++g_counts.made;
    if (g_notes) {
        g_notes->made(shape.packet, shape.length, g_scene_place, shape.item, g_effective_mode);
        note_item(shape.item);
    }
    if (g_solid_part) {
        send_table_place();
    }
    add_made_shape(shape);
    report_packet_words();
}

int made_layer_of(const uint32_t* packet)
{
    if (g_scene_shapes == game_display::SceneShapes::kGame) {
        return -1;
    }
    const int item = item_for(packet);
    return item >= 0 && drawn_at_first_packet(item_at(item).kind) ? item : -1;
}

// Draws all the shapes of an item drawn where its packets are, at its first packet
void draw_made_layer(int item)
{
    if (std::find(g_layers_drawn.begin(), g_layers_drawn.end(), item) != g_layers_drawn.end()) {
        return;
    }
    g_layers_drawn.push_back(item);
    const frame_interpolation::ItemKind kind = item_at(item).kind;
    // Before the 3D, the sky waits for it
    const bool hold = g_depth_test && !g_3d_begun && g_scene_place < 0 && behind_the_3d(kind);
    const size_t start = g_calls.size();
    const uint32_t mode = g_effective_mode, draw_mode = g_draw_mode;
    for (const frame_interpolation::Shape* layer_shape : g_made_layers) {
        const frame_interpolation::Shape& shape = *layer_shape;
        if (shape.item != item) {
            continue;
        }
        if (!hold) {
            wait_or_draw_sky(shape.packet);
        }
        ++g_counts.packets;
        ++g_counts.made;
        if (g_notes) {
            g_notes->made_at_first_packet(shape.packet, shape.length, item, g_effective_mode);
            note_item(shape.item);
        }
        add_made_shape(shape);
        report_packet_words();
    }
    if (hold) {
        g_sky.append(g_calls, start);
        g_calls.erase(start);
        g_effective_mode = mode;
        g_draw_mode = draw_mode;
    }
}

// At the first of an item's packets at the place being drawn
void draw_made_of_item(int item)
{
    if (g_item_drawn[size_t(item)] == g_places_begun) {
        return;
    }
    g_item_drawn[size_t(item)] = g_places_begun;
    if (g_item_at_place[size_t(item)] != g_places_begun) {
        return;
    }
    const frame_interpolation::Shape* const made = g_made.data();
    const uint32_t* const order = g_made_order.data();
    for (uint32_t i = g_item_first[size_t(item)]; i != kNoShape; i = g_next_of_item[i]) {
        draw_made(made[order[i]]);
    }
}

void start_place(int place)
{
    const frame_interpolation::Shape* const made = g_made.data();
    const uint32_t* const order = g_made_order.data();
    const size_t count = g_made_order.size();
    for (; g_made_next < count && made[order[g_made_next]].place > place; ++g_made_next) {
        ++g_counts.lost;
    }
    g_place_begin = g_made_next;
    while (g_made_next < count && made[order[g_made_next]].place == place) {
        ++g_made_next;
    }
    g_place_end = g_made_next;
    if (g_next_of_item.size() < count) {
        g_next_of_item.resize(count);
    }
    for (size_t i = g_place_begin; i < g_place_end; ++i) {
        const size_t item = size_t(made[order[i]].item);
        if (g_item_at_place[item] != g_places_begun) {
            g_item_at_place[item] = g_places_begun;
            g_item_first[item] = uint32_t(i);
        } else {
            g_next_of_item[g_item_last[item]] = uint32_t(i);
        }
        g_item_last[item] = uint32_t(i);
        g_next_of_item[i] = kNoShape;
    }
}

// The place's shapes that no packet of their item called for
void finish_place()
{
    const frame_interpolation::Shape* const made = g_made.data();
    const uint32_t* const order = g_made_order.data();
    for (size_t i = g_place_begin; i < g_place_end; ++i) {
        const frame_interpolation::Shape& shape = made[order[i]];
        if (g_item_drawn[size_t(shape.item)] != g_places_begun) {
            draw_made(shape);
        }
    }
    g_place_begin = g_place_end;
    ++g_places_begun;
}

void report_replaced(const uint32_t* packet, uint32_t length, int item)
{
    ++g_counts.replaced;
    if (g_notes) {
        g_notes->replaced(packet, length, g_scene_place, item, g_effective_mode);
    }
}

// A 4:3 frame takes this many parts of the screen's width, out of so many, in the frames the game builds
int g_build_narrowing[2] = {1, 1};

// A frame that would come out as the last one drawn of its game frame isn't drawn again
void send_frame()
{
    if (g_fingerprints && !g_drawing_again) {
        g_frame_fingerprint = g_calls.fingerprint();
    }
    if (!g_calls_path.empty() && !g_drawing_again) {
        if (FILE* file = std::fopen(g_calls_path.c_str(), "w")) {
            const std::string text = g_calls.describe();
            std::fwrite(text.data(), 1, text.size(), file);
            std::fclose(file);
        }
        g_calls_path.clear();
    }
    if (g_drawing_again && g_calls == *g_last_frame) {
        if (g_notes) {
            g_notes->line("\nNot sent, since it draws the same as the frame before.\n");
        }
        return;
    }
    if (g_restore_pending) {
        g_renderer->restore_area();
    }
    // PutDrawEnv starts the calls over for the next frame drawn, in the spare list's room
    std::shared_ptr<renderer::List> frame = g_renderer->spare_list();
    frame->swap(g_calls);
    g_last_frame = frame;
    g_renderer->draw(std::move(frame));
}

void clear_frame_drawing()
{
    g_3d_begun = false;
    g_solid_part = false;
    g_shadow_columns.clear();
    g_place_sent = renderer::kNoTablePlace;
    g_counts = {};
    g_see_through_3d.erase();
    g_sky.erase();
    g_screen_overlay = false;
    g_slide_y = 0;
    g_slide_x = 0;
    g_screen_side = 0;
    g_scene_place = -1;
}

// The remade shapes and the textures between frames, for a frame `progress` of the way from the game frame before
void make_frame_shapes(const uint32_t* first, float progress)
{
    // A game frame's own frame is made as the last between game frames, with the scene camera's fraction, so still
    // scenery doesn't jump
    if (g_frames_between && progress >= 1) {
        progress = std::nextafter(1.0f, 0.0f);
    }
    // Shapes made with the game's arithmetic are the frame drawn's, as the game drew it
    frame_interpolation::start_frame(g_scene_shapes == game_display::SceneShapes::kRemadeExact ? 1.0f : progress);
    g_frame_progress = progress;
    if (!g_drawing_again) {
        note_list(first);
    }
    make_remade_shapes();
    const auto added = frame_interpolation::add_frame_textures(progress, g_frames_between, g_calls);
    if (g_notes && (added.strips || added.palette_rows)) {
        char line[200];
        std::snprintf(line, sizeof(line),
                      "Between frames: %d strips of texture scrolled by copies are read at their window's place, %d "
                      "palette rows that fade are blended\n",
                      added.strips, added.palette_rows);
        g_notes->line(line);
    }
}

// A packet's shapes, or the remade shapes that take its place
void draw_packet(const uint32_t* packet, uint32_t length)
{
    walk_to(packet);
    if (const int layer = made_layer_of(packet); layer >= 0) {
        draw_made_layer(layer);
        report_replaced(packet, length, layer);
    } else if (const int item = made_item_of(packet); item >= 0) {
        draw_made_of_item(item);
        report_replaced(packet, length, item);
    } else {
        wait_or_draw_sky(packet);
        report_packet_start(packet, length);
        if (g_solid_part) {
            send_table_place();
        }
        add_packet(packet, length);
        report_packet_words();
    }
}

// The list starts at the last layer, as the game hands it to DrawOTagEnv
const uint32_t* first_packet(const DrawBuffer& buffer)
{
    return std::end(buffer.orderingTable) - 1;
}

// The frame's packets in the list's order, from its last layer down to layer 0. The game links its 3D table into one
// layer (4 in play, 3 in the sub-screen), and the 2D starts at the layer after it.
struct PacketWalk {
    explicit PacketWalk(const DrawBuffer& buffer) : layers(buffer.orderingTable), packet(first_packet(buffer)) {}
    void run();
    // Goes from a place of a scene table on to the next place with something to draw
    void enter_scene_place();
    // The 2D's first layer, where the held-back see-through 3D shapes are drawn
    void start_2d() const;
    // The packet linked after this one, or null at the list's end and at a link outside the game memory
    const uint32_t* next_packet() const;

    const std::span<const uint32_t> layers;
    const uint32_t* const scene_tables[2] = {SceneOrderingTable(0), SceneOrderingTable(1)};
    const int scene_depths = SceneDepths();
    const uint32_t* packet;
    const uint32_t* previous = nullptr;
    const uint32_t* layer_reached = nullptr;
    const uint32_t* layer_after_3d = nullptr;
};

void PacketWalk::run()
{
    for (int places = 0; packet && places < kMostPackets; ++places) {
        if (packet >= &layers.front() && packet <= &layers.back()) {
            layer_reached = packet;
        }
        enter_scene_place();
        if (packet == layer_after_3d) {
            start_2d();
        }
        const uint32_t length = packet_length(packet);
        if (length) {
            draw_packet(packet, length);
        }
        const uint32_t* const next = next_packet();
        previous = packet;
        packet = next;
    }
}

void PacketWalk::enter_scene_place()
{
    for (const uint32_t* table : scene_tables) {
        if (packet >= table && packet < table + scene_depths) {
            if (!layer_after_3d && layer_reached) {
                layer_after_3d = layer_reached - 1;
            }
            finish_place();
            const int next_made = g_made_next < g_made_order.size() ? g_made[g_made_order[g_made_next]].place : -1;
            packet = next_place_to_draw(packet, table, scene_depths, next_made);
            g_scene_place = int(packet - table);
            start_place(g_scene_place);
        }
    }
}

void PacketWalk::start_2d() const
{
    finish_place();
    g_scene_place = -1;
    if (g_notes) {
        char line[160];
        std::snprintf(line, sizeof(line),
                      "--- Layer %d starts (the HUD and other 2D): the %d held-back see-through 3D shapes are "
                      "drawn here ---\n",
                      int(packet - layers.data()), g_counts.see_through_3d);
        g_notes->line(line);
    }
    draw_see_through_3d();
}

const uint32_t* PacketWalk::next_packet() const
{
    if (getaddr(packet) == PACKET_LIST_END) {
        return nullptr;
    }
    const uint32_t* const next = linked_packet(packet);
    static bool reported = false;
    if (!next && !reported) {
        reported = true;
        SDL_Log("An ordering table leads to no packet, its rest isn't drawn: the link 0x%06X in %s", getaddr(packet),
                describe_address(packet).c_str());
        if (previous) {
            SDL_Log("  reached from 0x%08X in %s", previous[0], describe_address(previous).c_str());
        }
    }
    return next;
}

}  // namespace

extern "C" uint32_t TrianglesLeftOut(const uint32_t* corner, size_t corners, size_t stride)
{
    auto reach = [](int a, int b, int c) { return std::max(a, std::max(b, c)) - std::min(a, std::min(b, c)); };
    auto too_large = [&](size_t a, size_t b, size_t c) {
        const uint32_t first = corner[stride * a], second = corner[stride * b], third = corner[stride * c];
        return reach(packet_x(first), packet_x(second), packet_x(third)) >= 1024 ||
               reach(packet_y(first), packet_y(second), packet_y(third)) >= 512;
    };
    return (too_large(0, 1, 2) ? 1u : 0u) | (corners == 4 && too_large(1, 2, 3) ? 2u : 0u);
}

namespace game_display {

void add_drawing_area(int x, int y, int width, int height, int trim_left, int trim_right)
{
    // The PS1 keeps the area's corners in 10 bits across and 9 down
    const int left = x & 0x3FF, top = y & 0x1FF;
    g_area = {left, top, ((x + width - 1) & 0x3FF) - left + 1, ((y + height - 1) & 0x1FF) - top + 1};
    g_into->area(g_area, std::clamp(trim_left, 0, 255), std::clamp(trim_right, 0, 255));
}

void add_frame_area(float left, float right, int top, int height)
{
    int trim_left = 0, trim_right = 0;
    if (narrows(left, right)) {
        const float narrow_left = narrowed(left), narrow_right = narrowed(right);
        left = std::floor(narrow_left);
        right = std::ceil(narrow_right);
        trim_left = int(std::lround((narrow_left - left) * 256));
        trim_right = int(std::lround((right - narrow_right) * 256));
    }
    add_drawing_area(int(left + g_offset_x), top + g_frame_top, int(right - left), height, trim_left, trim_right);
}

void add_shape_call(const renderer::Shape& shape)
{
    if (shape.depth.drawing_order) {
        read_places();
    }
    g_into->shape(shape);
}

void add_quad(uint32_t command, float left, float top, float right, float bottom, uint32_t u, uint32_t v,
              float texture_width, float texture_height, uint32_t palette, float distance,
              renderer::DepthSettings depth)
{
    const bool textured = (command >> 24) & kTextured;
    renderer::Shape shape;
    shape.corner_count = 4;
    shape.texture = texture_of(command >> 24);
    shape.page = uint16_t(g_draw_mode & 0x09FF);
    shape.palette = uint16_t(palette);
    shape.blend = blend_of((command >> 24) & kSeeThrough, textured ? g_draw_mode : g_effective_mode);
    shape.corners[0] = exact_corner(left, top, distance, command);
    shape.corners[1] = exact_corner(right, top, distance, command);
    shape.corners[2] = exact_corner(left, bottom, distance, command);
    shape.corners[3] = exact_corner(right, bottom, distance, command);
    if (textured) {
        // A sprite reaching the edge of its texture page ends at texture coordinate 256
        const float u0 = float(u), v0 = float(v), u1 = u0 + texture_width, v1 = v0 + texture_height;
        shape.corners[0].u = shape.corners[2].u = u0;
        shape.corners[1].u = shape.corners[3].u = u1;
        shape.corners[0].v = shape.corners[1].v = v0;
        shape.corners[2].v = shape.corners[3].v = v1;
    }
    depth.rectangle = textured;
    shape.depth = depth;
    add_shape_call(shape);
    if (textured) {
        note_texture_page(g_draw_mode);
    }
}

void add_rectangle(const uint32_t* words, float x, float y, uint32_t code, bool precise, float distance,
                   renderer::DepthSettings depth, const float* size)
{
    const bool textured = code & kTextured;
    size_t at = 2;
    const uint32_t texture = textured ? words[at++] : 0;
    int width = 1, height = 1;
    switch ((code >> 3) & 3) {
    case 0:
        width = int16_t(words[at]);
        height = int16_t(words[at] >> 16);
        break;
    case 2:
        width = height = 8;
        break;
    case 3:
        width = height = 16;
        break;
    }
    const float drawn_width = size ? size[0] : float(width), drawn_height = size ? size[1] : float(height);
    const bool narrow = narrows(x, x + float(width));
    // A narrowed sprite stays a sprite, so its texels are counted in whole numbers
    const float toward = 2 * narrowed_toward();
    const bool as_sprite = !narrow || (textured && g_narrow_of <= 255 && toward == std::floor(toward) &&
                                       std::fabs(toward) < 32768);
    if (drawn_width == float(width) && drawn_height == float(height) && as_sprite) {
        renderer::Shape sprite;
        sprite.kind = renderer::ShapeKind::kSprite;
        sprite.corner_count = 1;
        sprite.texture = texture_of(words[0] >> 24);
        sprite.blend = blend_of((words[0] >> 24) & kSeeThrough, g_effective_mode);
        sprite.page = uint16_t(g_effective_mode);
        sprite.palette = uint16_t(texture >> 16);
        // The PS1 keeps a rectangle's size in 10 bits across and 9 down
        sprite.width = uint16_t(width & 0x3FF);
        sprite.height = uint16_t(height & 0x1FF);
        if (narrow) {
            depth.narrow_to = uint8_t(g_narrow_to);
            depth.narrow_of = uint8_t(g_narrow_of);
            depth.narrow_toward = int16_t(toward) + 2 * g_drawing_offset_x;
        }
        if (narrow || precise || depth.test != renderer::kNoDepthTest || depth.drawing_order) {
            sprite.corners[0] = exact_corner(x, y, distance, words[0]);
            sprite.depth = depth;
        } else {
            sprite.corners[0] = whole_corner(position(x, y), words[0]);
        }
        sprite.corners[0].u = float(texture & 0xFF);
        sprite.corners[0].v = float((texture >> 8) & 0xFF);
        add_shape_call(sprite);
        return;
    }
    const uint32_t quad = kPolygon | kFourCorners | (textured ? kTextured | ((words[0] >> 24) & kRawTexture) : 0);
    const uint32_t shape = quad << 24 | (words[0] & (kSeeThrough << 24 | 0xFFFFFF));
    const float left = narrow ? narrowed(x) : x, right = narrow ? narrowed(x + drawn_width) : x + drawn_width;
    add_quad(shape, left, y, right, y + drawn_height, texture & 0xFF, (texture >> 8) & 0xFF, drawn_width, drawn_height,
             texture >> 16, distance, depth);
}

void add_band(const float* inner, const float* outer, size_t corners, uint32_t color, bool smooth)
{
    float places[2][2 * renderer::kBandCorners];
    for (size_t k = 0; k < 2 * corners; ++k) {
        const float offset = float(k % 2 == 0 ? g_drawing_offset_x : g_drawing_offset_y);
        places[0][k] = inner[k] + offset;
        places[1][k] = outer[k] + offset;
    }
    if (smooth) {
        g_into->band({places[0], 2 * corners}, {places[1], 2 * corners}, color);
        return;
    }
    for (size_t i = 0; i < corners; ++i) {
        const size_t next = (i + 1) % corners;
        renderer::Shape side;
        side.corner_count = 4;
        const float* const around[] = {places[0] + 2 * i, places[0] + 2 * next, places[1] + 2 * i,
                                       places[1] + 2 * next};
        for (int k = 0; k < 4; ++k) {
            side.corners[k].x = around[k][0];
            side.corners[k].y = around[k][1];
            side.corners[k].color = color & 0xFFFFFF;
        }
        add_shape_call(side);
    }
}

bool add_triangle_outline(const float* corners, uint32_t color, bool narrow, bool smooth)
{
    const float x[3] = {corners[0], corners[2], corners[4]}, y[3] = {corners[1], corners[3], corners[5]};
    auto length = [&](int i, int j) {
        return std::sqrt((x[j] - x[i]) * (x[j] - x[i]) + (y[j] - y[i]) * (y[j] - y[i]));
    };
    const float a = length(1, 2), b = length(2, 0), c = length(0, 1), perimeter = a + b + c;
    const float twice_area = std::abs((x[1] - x[0]) * (y[2] - y[0]) - (x[2] - x[0]) * (y[1] - y[0]));
    if (twice_area < 1e-3f) {
        return false;
    }
    // Scaled about the middle of the circle inside the triangle, every edge moves by the same distance
    const float radius = twice_area / perimeter;
    const float middle_x = (a * x[0] + b * x[1] + c * x[2]) / perimeter;
    const float middle_y = (a * y[0] + b * y[1] + c * y[2]) / perimeter;
    const float out = (radius + 0.5f) / radius, in = std::max(radius - 0.5f, 0.0f) / radius;
    float outer[6], inner[6];
    for (int i = 0; i < 3; ++i) {
        const float ox = middle_x + (x[i] - middle_x) * out, ix = middle_x + (x[i] - middle_x) * in;
        outer[2 * i] = narrow ? narrowed(ox) : ox;
        outer[2 * i + 1] = middle_y + (y[i] - middle_y) * out;
        inner[2 * i] = narrow ? narrowed(ix) : ix;
        inner[2 * i + 1] = middle_y + (y[i] - middle_y) * in;
    }
    add_band(inner, outer, 3, color, smooth);
    return true;
}

uint32_t text_style(float size, bool bold, float squeeze)
{
    return uint32_t(std::clamp(std::lround(size * kTextPixelSteps), 1l, long(kTextSizeBits))) |
           (bold ? kTextBold : 0u) |
           uint32_t(std::clamp(std::lround(squeeze * kTextSqueezeSteps), 1l, 0xFFFFl)) << kTextSqueezeShift;
}

uint32_t with_top_byte(uint32_t color, float amount)
{
    return (color & 0xFFFFFF) | uint32_t(std::clamp(std::lround(amount * 256), 0l, 255l)) << 24;
}

void add_text(float x, float y, uint32_t style, uint32_t color, uint32_t border, std::u16string_view characters)
{
    const bool narrow = g_narrow != 1.0f && !g_screen_overlay;
    const float squeeze = float(style >> kTextSqueezeShift) / kTextSqueezeSteps * (narrow ? g_narrow : 1.0f);
    x += g_slide_x;
    // Rounded to the marks' 16ths of a pixel
    const long x16 = std::lround((narrow ? narrowed(x) : x) * kTextPixelSteps);
    const long y16 = std::lround((y + g_slide_y) * kTextPixelSteps);
    renderer::TextLine line;
    line.x = float(int16_t(x16)) / kTextPixelSteps + float(g_drawing_offset_x);
    line.y = float(int16_t(y16)) / kTextPixelSteps + float(g_drawing_offset_y);
    line.size = float(style & kTextSizeBits) / kTextPixelSteps;
    line.weight = (style & kTextBold) ? 1 : 0;
    line.squeeze = float(std::clamp(std::lround(squeeze * kTextSqueezeSteps), 1l, 0xFFFFl)) / kTextSqueezeSteps;
    line.color = color & 0xFFFFFF;
    line.thicker = float(color >> 24) / 256.0f;
    line.border_color = border & 0xFFFFFF;
    line.border = float(border >> 24) / 256.0f;
    g_into->text(line, characters);
}

void connect(GameRenderer& renderer)
{
    drawing_report::describe_screens_with(ui_screens::describe);
    g_renderer = &renderer;
}

uint16_t uploaded_pixel(int x, int y)
{
    return g_renderer ? g_renderer->uploaded_pixel(x, y) : 0;
}

void display_to_frame(float& x, float& y)
{
    x += g_frame_left;
    y += float(g_frame_top) - g_offset_y;
    if (g_narrow != 1.0f) {
        const float middle = g_frame_left + g_frame_width / 2;
        x = middle + (x - middle) / g_narrow;
    }
}

void set_original_look(bool whole_pixel_corners, bool flat_textures, bool drawing_order, bool stepped_fog,
                  bool stepped_rings, bool cut_colors)
{
    g_cut_colors = cut_colors;
    g_renderer->set_cut_colors(cut_colors);
    g_whole_pixel_corners = whole_pixel_corners;
    g_chipCorners = whole_pixel_corners;
    g_geometry.preciseFacing = !whole_pixel_corners;
    g_depth_test = !drawing_order;
    g_flat_textures = flat_textures;
    g_renderer->set_flat_textures(flat_textures);
    g_smooth_fog = !stepped_fog;
    frame_interpolation::set_round_rings(!stepped_rings);
    frame_interpolation::set_shared_planes(g_depth_test && g_scene_shapes != SceneShapes::kGame);
}

void set_scene_shapes(SceneShapes from)
{
    g_scene_shapes = from;
    frame_interpolation::set_shared_planes(g_depth_test && from != SceneShapes::kGame);
}

SceneShapes scene_shapes()
{
    return g_scene_shapes;
}

const char* scene_shapes_name(SceneShapes from)
{
    switch (from) {
    case SceneShapes::kGame:
        return "the game's own shapes";
    case SceneShapes::kRemadeExact:
        return "remade with the game's arithmetic";
    case SceneShapes::kRemade:
        break;
    }
    return "remade";
}

void fingerprint_frames(bool on)
{
    g_fingerprints = on;
}

uint64_t frame_fingerprint()
{
    return g_frame_fingerprint;
}

void write_drawing_calls(const std::string& path)
{
    g_calls_path = path;
}

void set_screen_shape(int width, int height)
{
    // A 4:3 frame's width against the screen's, in lowest terms
    const int common = std::gcd(4 * height, 3 * width);
    const int to = 4 * height < 3 * width ? 4 * height / common : 1, of = 4 * height < 3 * width ? 3 * width / common : 1;
    g_build_narrowing[0] = to;
    g_build_narrowing[1] = of;
    // Half the PS1's 320 pixels, as many times wider, rounded up
    g_screenExtraWidth = (160 * (of - to) + to - 1) / to;
    set_map_view_width(float(of) / float(to));
}

void set_frames_between(bool on)
{
    g_frames_between = on;
}

}  // namespace game_display

extern "C" {

int g_screenExtraWidth = 0;

void ReportFrameNotDrawn(int frozen)
{
    report_not_drawn(frozen ? "the game froze the display, so the screen keeps its last frame"
                            : "nothing is drawn in it, so the screen keeps its last frame");
}

void BeginFrameBuild(void)
{
    std::copy_n(g_build_narrowing, 2, frame_hooks::building().narrowing);
    message_text::new_frame();
}

void BeginFrameDraws(void)
{
    // The corners the game recorded while it built this frame are used to draw it; the next frame's start afresh
    frame_hooks::begin_drawing();
    g_built = &frame_hooks::drawn();
    // Each frame is drawn and shown for the screen's shape it was built for, since 4:3 has nothing at a wide screen's
    // sides
    g_narrow_to = g_built->narrowing[0];
    g_narrow_of = g_built->narrowing[1];
    g_narrow = float(g_narrow_to) / float(g_narrow_of);
    g_renderer->set_display_aspect(float(4 * g_narrow_of) / float(3 * g_narrow_to));
    g_renderer->set_narrowing(g_narrow_of);
    ++g_frames;
    frame_interpolation::begin_frame_draws();
    give_owner_marks();
    give_fog_table();
}

void DrawFrame(const DrawBuffer* buffer, int again, float progress)
{
    const uint64_t started = SDL_GetPerformanceCounter();
    g_drawing_again = again != 0;
    g_restore_pending = g_drawing_again && g_restore_area;
    if (!g_drawing_again) {
        g_restore_area = false;
    }
    g_walk_next = 0;
    g_filled_next = 0;
    g_walk_packet = nullptr;
    const bool shown = DisplayShown() != 0;
    g_renderer->set_display_enabled(shown);
    if (!shown) {
        if (!g_drawing_again) {
            report_not_drawn("the game turned drawing off");
        }
        send_frame();
        return;
    }
    clear_frame_drawing();
    g_card_times = g_renderer->take_times();
    if (drawing_report::noting()) {
        report_frame_start(g_drawing_again, progress);
    }
    make_frame_shapes(first_packet(*buffer), progress);
    PacketWalk walk(*buffer);
    walk.run();
    finish_place();
    draw_see_through_3d();
    draw_waiting_sky();
    // A game frame that isn't cleared and doesn't link its 3D table builds its frame over what its area held, so each
    // frame after the first starts from what the area held before it
    if (!g_drawing_again && g_frames_between && !g_frame_cleared && !walk.layer_after_3d) {
        g_restore_area = true;
        g_renderer->keep_area({int(g_frame_left + g_offset_x), g_frame_top, int(g_frame_width), g_frame_height});
    }
    send_frame();
    note_frame_stats(started);
    if (g_fog_palettes_changed) {
        g_fog_palettes_changed = false;
        measure_fog_color();
    }
    report_frame_end();
}

int FrameDrawsNothing(const DrawBuffer* buffer)
{
    const uint32_t* packet = first_packet(*buffer);
    for (int places = 0; packet && places < kMostPackets; ++places, packet = linked_packet(packet)) {
        if (packet_length(packet)) {
            return 0;
        }
    }
    return 1;
}

}  // extern "C"
