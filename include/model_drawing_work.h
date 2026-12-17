#ifndef MML2_MODEL_DRAWING_WORK_H
#define MML2_MODEL_DRAWING_WORK_H

#include "pose.h"

#define g_modelDrawFlags (*(int32_t *)FAST_MEMORY(0x1F8000E0))
/* Subtracted from each polygon's depth to find its place in the ordering table. */
#define g_modelDepthStart (*(int32_t *)FAST_MEMORY(0x1F8000E4))
/* The color of polygons drawn without vertex colors, and the vertex colors of the part being drawn. */
#define g_modelDefaultColor (*(uint32_t *)FAST_MEMORY(0x1F8002F8))
#define g_modelVertexColors (*(uint32_t **)FAST_MEMORY_POINTER(0x1F8002FC))
/* Added to each texture coordinate (low half) and to the texture page (high half). */
#define g_modelExtraUv (*(uint32_t *)FAST_MEMORY(0x1F8003FC))
#define g_modelExtraUvOffset (*(uint16_t *)FAST_MEMORY(0x1F8003FC))
#define g_modelExtraTpage (*(uint16_t *)FAST_MEMORY(0x1F8003FE))

#endif
