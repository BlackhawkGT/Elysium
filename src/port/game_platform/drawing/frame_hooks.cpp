#include "game_platform/drawing/frame_hooks.h"

#include "game_platform/drawing/game_display.h"
#include "game_platform/drawing/packet_memory.h"
#include "game_platform/frame_interpolation/frame_interpolation.h"
#include "game_platform/game_prefix.h"

#include <cmath>
#include <cstring>
#include <iterator>
#include <unordered_map>

extern "C" {
#include "libgpu.h"
#include "main_video.h"
#include "packet_tags.h"
}

namespace frame_hooks {

namespace {

BuiltFrame g_frames[2];
int g_building = 0;  // the frame the hooks fill while the game builds it

template <class Note>
void sort_by_packet(ByPacket<Note>& list)
{
    std::stable_sort(list.begin(), list.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
}

}  // namespace

BuiltFrame& building()
{
    return g_frames[g_building];
}

const BuiltFrame& drawn()
{
    return g_frames[g_building ^ 1];
}

void begin_drawing()
{
    g_building ^= 1;
    BuiltFrame& next = g_frames[g_building];
    next.decals.clear();
    next.corners_made_on_screen.clear();
    next.fixed_on_screen.clear();
    next.corners_at.clear();
    next.fogged.clear();
    next.shadow_casters.clear();
    next.platforms.clear();
    next.high_casters.clear();
    BuiltFrame& built = g_frames[g_building ^ 1];
    sort_by_packet(built.decals);
    sort_by_packet(built.corners_made_on_screen);
    std::sort(built.fixed_on_screen.begin(), built.fixed_on_screen.end());
    sort_by_packet(built.shadow_casters);
}

}  // namespace frame_hooks

using namespace frame_hooks;

namespace {
// Who cast the shadows queued for the frame being built (HookShadowCaster)
std::unordered_map<const void*, const void*> g_queued_casters;
}  // namespace

extern "C" {

void HookShadowCaster(const void* queued, const EntityBody* caster)
{
    g_queued_casters[queued] = caster;
}

int HookShadowTooHigh(const void* queued, int too_high)
{
    if (const auto found = g_queued_casters.find(queued); too_high && found != g_queued_casters.end()) {
        building().high_casters.push_back(found->second);
        frame_interpolation::note_shadow(nullptr, queued, found->second);
    }
    return too_high;
}

void HookPlatform(const void* entity, int kind)
{
    if (kind == 1 || kind == 3) {
        building().platforms.insert(entity);
    }
}

void HookShadowPacket(const void* packet, const void* queued)
{
    const void* caster = nullptr;
    if (const auto found = g_queued_casters.find(queued); found != g_queued_casters.end()) {
        caster = found->second;
        building().shadow_casters.push_back({static_cast<const uint32_t*>(packet), caster});
    }
    frame_interpolation::note_shadow(packet, queued, caster);
}

void HookFoggedMapPackets(const void* first, const void* end, int step)
{
    if (end > first) {
        building().fogged.push_back({static_cast<const uint8_t*>(first), static_cast<const uint8_t*>(end), step});
    }
}

void HookDecalPacket(const void* packet, int tolerance)
{
    building().decals.push_back({static_cast<const uint32_t*>(packet), uint8_t(std::clamp(tolerance, 0, 255))});
}

// A packet's corner hooks come one after another, so only the last packet needs checking
static MadeCorners& made_corners(const void* packet)
{
    auto& made = building().corners_made_on_screen;
    if (made.empty() || made.back().first != packet) {
        made.push_back({static_cast<const uint32_t*>(packet), MadeCorners{}});
    }
    return made.back().second;
}

void HookCornersMadeOnScreen(const void* packet, unsigned corners)
{
    made_corners(packet).made |= uint8_t(corners);
}

// The point stored at a place while the frame is built, when the place still holds it
static const StoredCorner* point_stored_at(const void* point)
{
    const StoredCorner* const found = building().corners_at.find(point);
    uint32_t position;
    std::memcpy(&position, point, sizeof(position));
    return found && found->position == position ? found : nullptr;
}

static void note_corners(const void* packet, unsigned corners, const void* first, const void* second, float toward_x,
                         float toward_y)
{
    const StoredCorner* const from = point_stored_at(first);
    const StoredCorner* const to = second ? point_stored_at(second) : nullptr;
    if (!from || (second && !to)) {
        return;
    }
    MadeCorners& made = made_corners(packet);
    for (size_t i = 0; i < std::size(made.from); ++i) {
        if (corners >> i & 1) {
            made.from[i] = *from;
            if (to) {
                made.second[i] = *to;
                made.toward[i][0] = toward_x;
                made.toward[i][1] = toward_y;
            }
        }
    }
    made.from_point |= uint8_t(corners & 15);
    made.between = uint8_t(to ? made.between | (corners & 15) : made.between & ~corners);
}

void HookCornersMadeFrom(const void* packet, unsigned corners, const void* point)
{
    note_corners(packet, corners, point, nullptr, 0, 0);
}

void HookCornersMadeBetween(const void* packet, unsigned corners, const void* first, const void* second, int part,
                            int parts)
{
    note_corners(packet, corners, first, second, float(part) / float(parts), float(part) / float(parts));
}

// The parts the game last drew at random for a corner between two points, across and down
static int g_noted_parts[2];

int HookCornerPart(int axis, int part)
{
    g_noted_parts[axis & 1] = part;
    return part;
}

void HookCornersMadeBetweenParts(const void* packet, unsigned corners, const void* first, const void* second, int parts)
{
    note_corners(packet, corners, first, second, float(g_noted_parts[0]) / float(parts),
                 float(g_noted_parts[1]) / float(parts));
}

// A stored point taken to the whole pixels the game now keeps at `place`, with its exact place moved as far
static StoredCorner moved_to(StoredCorner corner, const void* place)
{
    uint32_t position;
    std::memcpy(&position, place, sizeof(position));
    corner.corner.x += float(packet_x(position) - packet_x(corner.position));
    corner.corner.y += float(packet_y(position) - packet_y(corner.position));
    corner.position = position;
    return corner;
}

void HookScreenPointMadeFrom(const void* made, const void* point)
{
    const StoredCorner* const from = point_stored_at(point);
    if (!from) {
        building().corners_at.erase(made);
        return;
    }
    building().corners_at.set(made, moved_to(*from, made));
}

void HookScreenPointMoved(const void* point)
{
    auto& stored = building().corners_at;
    if (const StoredCorner* const found = stored.find(point)) {
        stored.set(point, moved_to(*found, point));
    }
}

void HookFixedOnScreen(const void* shape)
{
    building().fixed_on_screen.push_back(shape);
}

void HookScreenPoint(const void* stored, uint32_t position, float x, float y, float distance)
{
    const int32_t point = frame_interpolation::note_stored_point(stored, position, x, y, distance);
    if (distance <= 0 || !std::isfinite(x) || !std::isfinite(y)) {
        // Behind the camera the fractions mean nothing, so the corner keeps its whole pixels with no distance
        building().corners_at.set(stored, {position, {float(packet_x(position)), float(packet_y(position)), 0}, point});
        return;
    }
    building().corners_at.set(stored, {position, {x, y, distance}, point});
}

int StoredScreenPoint(const void* at, uint32_t position, float* x, float* y, float* distance)
{
    const StoredCorner* const found = building().corners_at.find(at);
    if (!found || found->position != position) {
        return 0;
    }
    *x = found->corner.x;
    *y = found->corner.y;
    *distance = found->corner.depth;
    return 1;
}

void CopyScreenPoints(void* to, const void* from, size_t bytes)
{
    size_t at = 0;
    for (; at + sizeof(uint32_t) <= bytes; at += sizeof(uint32_t)) {
        CopyScreenPoint(static_cast<uint8_t*>(to) + at, static_cast<const uint8_t*>(from) + at);
    }
    std::memcpy(static_cast<uint8_t*>(to) + at, static_cast<const uint8_t*>(from) + at, bytes - at);
}

void CopyScreenPoint(void* to, const void* from)
{
    std::memcpy(to, from, sizeof(uint32_t));
    auto& stored = building().corners_at;
    if (const StoredCorner* const found = stored.find(from)) {
        stored.set(to, *found);
    } else {
        stored.erase(to);
    }
}

// What the game links into one place of an ordering table between a Begin and an End call is wrapped in two commands,
// one before the first new packet and one after the last.
struct WrappedLinks {
    uint32_t* table_place = nullptr;
    uint32_t before = 0;
};
static WrappedLinks g_overlay_links, g_side_links, g_slide_links;
static int g_side_links_side = 0, g_slide_links_lower = 0;

static void wrap_links(WrappedLinks& links, uint32_t begin_command, uint32_t end_command, const uint32_t* words = nullptr,
                       size_t count = 0)
{
    uint32_t* const table_place = links.table_place;
    links.table_place = nullptr;
    const uint32_t link_before = getaddr(&links.before);
    if (!table_place || getaddr(table_place) == link_before) {
        return;  // nothing was linked
    }
    auto* last = const_cast<uint32_t*>(linked_packet(table_place));
    for (int steps = 0;; ++steps) {
        if (steps == kMostPackets || !last) {
            return;  // not a list of packets that leads back to what the table held there
        }
        if (getaddr(last) == link_before) {
            break;
        }
        last = const_cast<uint32_t*>(linked_packet(last));
    }
    uint32_t*& free = g_nextPacket;
    uint32_t* const begin = free;
    uint32_t* const end = free + 2 + count;
    free = end + 2;
    setaddr(end, link_before);
    setlen(end, 1);
    end[1] = end_command;
    setaddr(last, PACKET_LINK(end));
    setaddr(begin, getaddr(table_place));
    setlen(begin, 1 + count);
    begin[1] = begin_command;
    std::copy_n(words, count, begin + 2);
    setaddr(table_place, PACKET_LINK(begin));
}

extern "C++" {
namespace game_display {
void wrap_run(uint32_t* table_place, uint32_t before, uint32_t begin_command, uint32_t end_command, const uint32_t* words,
              size_t count)
{
    WrappedLinks links{table_place, before};
    wrap_links(links, begin_command, end_command, words, count);
}

bool fixed_on_screen(const void* shape)
{
    const std::vector<const void*>& fixed = drawn().fixed_on_screen;
    return std::binary_search(fixed.begin(), fixed.end(), shape);
}
}  // namespace game_display
}

void BeginScreenOverlay(uint32_t* table_place)
{
    g_overlay_links = {table_place, *table_place};
}

void EndScreenOverlay(void)
{
    wrap_links(g_overlay_links, game_display::kScreenOverlayBegin, game_display::kScreenOverlayEnd);
}

void BeginScreenSide(uint32_t* table_place, int side)
{
    g_side_links = {table_place, *table_place};
    g_side_links_side = side;
}

void EndScreenSide(void)
{
    wrap_links(g_side_links, game_display::kScreenSideBegin | uint32_t(g_side_links_side & 3),
               game_display::kScreenSideEnd);
}

void BeginScrollSlide(uint32_t* table_place, int lower)
{
    g_slide_links = {table_place, *table_place};
    g_slide_links_lower = lower;
}

void EndScrollSlide(void)
{
    wrap_links(g_slide_links, game_display::kSlideBegin | uint16_t(g_slide_links_lower), game_display::kSlideEnd);
}

// The frame's 8 layers as they were before 2D that scrolls both ways was linked into them
static uint32_t* g_shift_layers = nullptr;
static decltype(DrawBuffer::orderingTable) g_shift_before;

void BeginShiftedDrawing(void)
{
    g_shift_layers = g_currentDrawBuffer->orderingTable;
    std::copy_n(g_shift_layers, std::size(g_shift_before), g_shift_before);
}

void EndShiftedDrawing(int right, int lower)
{
    uint32_t* const layers = g_shift_layers;
    g_shift_layers = nullptr;
    if (!layers || (right == 0 && lower == 0)) {
        return;
    }
    const uint32_t word = uint32_t(uint16_t(int16_t(right))) | uint32_t(uint16_t(int16_t(lower))) << 16;
    for (size_t i = 0; i < std::size(g_shift_before); ++i) {
        WrappedLinks links{&layers[i], g_shift_before[i]};
        wrap_links(links, game_display::kShiftBegin, game_display::kSlideEnd, &word, 1);
    }
}

}  // extern "C"
