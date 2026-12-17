#ifndef MML2_MAP_DRAWING_H
#define MML2_MAP_DRAWING_H

#include "map_tile_work.h"
#include "map_drawing_work.h"
#include "angles.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gpu_primitives.h"
#include "map_cell_drawing.h"
#include "map_render_state.h"
#include "map_piece.h"
#include "map_piece_views.h"
#include "map_streams.h"
#include "packet_tags.h"
#include "game_macros.h"
#include "sine_cosine_table.h"
#include "sky_effects.h"
#include "wrapped_weapon_updates.h"

/* What the map tile and mesh drawers keep in fast memory at fixed addresses, next to g_mapTileWork and g_mapDrawing. */
#define g_tileCorner1X (*(int16_t *)FAST_MEMORY(0x1F8000C8))
#define g_tileCorner1Z (*(int16_t *)FAST_MEMORY(0x1F8000CC))
#define g_tileCorner2Z (*(int16_t *)FAST_MEMORY(0x1F8000D4))
#define g_tileScreenPoints ((int16_t *)FAST_MEMORY(0x1F800110))
#define g_tileScreenY(index) (*(uint16_t *)FAST_MEMORY(0x1F800112 + (index) * 4))
#define g_tilePolygonUvs ((uint16_t *)FAST_MEMORY(0x1F800160))
#define g_tileSplitCornerIndex(index) (*(uint8_t *)FAST_MEMORY(0x1F800180 + (index)))
#define g_tileCornerIndex(index) (*(uint8_t *)FAST_MEMORY(0x1F800184 + (index)))
#define g_tileCornerOrderIndex (*(uint8_t *)FAST_MEMORY(0x1F800194))
#define g_tileCornerUv(index) (*(uint16_t *)FAST_MEMORY(0x1F80019C + ((index) << 1)))
#define g_tileQuadrantUv(index) (*(uint16_t *)FAST_MEMORY(0x1F8001A4 + ((index) << 1)))
#define g_tileScreenArea (*(int32_t *)FAST_MEMORY(0x1F8001C4))
#define g_lightPatternBytes ((signed char *)g_lightPattern)
#define PACKED_TILE_FIELD(packet, field) ((packet)[offsetof(MapTileQuadPacket, field) / sizeof(uint32_t)])

#endif
