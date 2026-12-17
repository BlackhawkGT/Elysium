#ifndef MML2_MAP_STREAMS_H
#define MML2_MAP_STREAMS_H

#include "map_piece_data.h"

#include "map_render_state.h"
#include "texture_value_animation.h"

#define vertexCursor (*(uint32_t **)FAST_MEMORY_POINTER(0x1F80018C))
#define uvCursor (*(uint32_t **)FAST_MEMORY_POINTER(0x1F800190))
#define colorCursor (*(uint32_t **)FAST_MEMORY_POINTER(0x1F800194))

extern uint32_t g_lightPattern[64];

#endif
