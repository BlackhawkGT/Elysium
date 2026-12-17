#include "game_platform/frame_interpolation/internal.h"

namespace frame_interpolation {

// The world map's tiles (Stage01_DrawBackgroundTiles) and place markers (Stage01_DrawMarkers), their sprites moving
// with the scroll by fractions of a pixel between frames.
void make_world_map_item(const WorldMapDraw& draw, bool exact, bool moving, int item, std::vector<Shape>& shapes)
{
    float dx = 0, dy = 0;
    if (!exact && moving && draw.before >= 0) {
        const WorldMapDraw& earlier = g_game_frames[g_before].world_maps[size_t(draw.before)];
        dx = float(draw.scroll[0] - earlier.scroll[0]) * (1 - g_progress);
        dy = -float(draw.scroll[1] - earlier.scroll[1]) * (1 - g_progress);
    }
    const bool smooth = dx != 0 || dy != 0;
    for (const auto* packet = reinterpret_cast<const uint32_t*>(draw.first);
         reinterpret_cast<const uint8_t*>(packet) < draw.end; packet += packet_length(packet) + 1) {
        const uint32_t length = packet_length(packet);
        const bool sprite = length == 4 && is_sized_sprite(packet[1] >> 24);
        Shape& shape = new_shape(shapes, -1, item, length);
        std::copy_n(packet + 1, length, shape.packet + 1);
        if (sprite && smooth) {
            const float x = float(packet_x(packet[2])) + dx, y = float(packet_y(packet[2])) + dy;
            shape.packet[2] = uint32_t(int(std::floor(y))) << 16 | uint16_t(int(std::floor(x)));
            shape.floats = true;
            shape.x[0] = x;
            shape.y[0] = y;
        }
    }
}

}  // namespace frame_interpolation

extern "C" {

void BeginFIWorldMap(const void* owner, int scroll_x, int scroll_y)
{
    using namespace frame_interpolation;
    WorldMapDraw& draw = begin_draw(g_game_frames[g_building].world_maps, owner);
    draw.scroll[0] = int16_t(scroll_x);
    draw.scroll[1] = int16_t(scroll_y);
}

void EndFIWorldMap(void)
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].world_maps, ItemKind::kWorldMap);
}

}  // extern "C"
