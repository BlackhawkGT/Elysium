#ifndef MML2_MAP_RENDER_STATE_H
#define MML2_MAP_RENDER_STATE_H

#include "map_piece.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "texture_value_animation.h"

#define g_nearDrawDistance (*(uint16_t *)FAST_MEMORY(0x1F80000E))
#define g_mapViewTranslation ((WorldPoint *)FAST_MEMORY(0x1F80003C))
#define g_mapData (*(int **)FAST_MEMORY_POINTER(0x1F800080))
#define g_currentMapCell (*(MapCell **)FAST_MEMORY_POINTER(0x1F800090))
#define g_mapFlags (*(uint8_t *)FAST_MEMORY(0x1F80009B))
#define g_nearTileDistance (*(uint16_t *)FAST_MEMORY(0x1F80009C))
#define g_highDetailDistance (*(uint16_t *)FAST_MEMORY(0x1F80009E))
#define g_mediumDetailDistance (*(uint16_t *)FAST_MEMORY(0x1F8000A0))
#define g_mapSplitDistance (*(uint16_t *)FAST_MEMORY(0x1F8000A2))
#define g_mapTileUvs (*(uint32_t **)FAST_MEMORY_POINTER(0x1F8000A4))
#define g_mapFogLevels (*(int32_t **)FAST_MEMORY_POINTER(0x1F8000A8))
#define g_animatedValueSequences (*(TextureValueAnimation **)FAST_MEMORY_POINTER(0x1F8000B0))
#define g_animatedValueSequenceCount (*(uint8_t *)FAST_MEMORY(0x1F8000B4))
#define g_lightPatternDistance (*(uint16_t *)FAST_MEMORY(0x1F8000B6))
#define g_lightPatternScrollX (*(int16_t *)FAST_MEMORY(0x1F8000B8))
#define g_lightPatternScrollZ (*(int16_t *)FAST_MEMORY(0x1F8000BA))
#define g_lightPatternSpeedX (*(uint8_t *)FAST_MEMORY(0x1F8000BC))
#define g_lightPatternSpeedZ (*(uint8_t *)FAST_MEMORY(0x1F8000BD))
extern void (*g_mapTileColorAdjust)(void);
void IgnoreMapTileColor(void);

#endif
