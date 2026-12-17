#ifndef MML2_ELYSIUM_LIGHT_EFFECT_H
#define MML2_ELYSIUM_LIGHT_EFFECT_H

#include "entity.h"
#include "struct_copies.h"
#include "world_map_marker_data.h"

/* Four corner indices per face of the light's quads. */
extern uint8_t g_elysiumLightEffectFaces[4][4];

/* What the quad drawing keeps in fast memory, from 0x1F8000C0. */
typedef struct ElysiumLightWork {
    PaddedShortVector corners[9]; /* 0x1F8000C0 */
    uint8_t _48[8];
    MapPoint screenCorners[9]; /* 0x1F800110 */
    uint8_t _74[0x4C];
    uint32_t face; /* 0x1F800180 - the current face's four corner indices */
    uint8_t _C4[0x6C];
    int faceDepths[4]; /* 0x1F8001F0 */
} ElysiumLightWork;

#define g_elysiumLightWork (*(ElysiumLightWork *)FAST_MEMORY(0x1F8000C0))
/* The bytes of ElysiumLightWork.face, read through their own address. */
#define faceCornerIndices ((uint8_t *)FAST_MEMORY(0x1F800180))

uint32_t ElysiumLightEffect_DrawQuads(Unit *self);

#endif
