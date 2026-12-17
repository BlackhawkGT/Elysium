#ifndef MML2_CAMERA_ORBIT_H
#define MML2_CAMERA_ORBIT_H

#include "camera.h"
#include "map_render_state.h"
#include "libgte.h"
#include "game_macros.h"

#define g_transposedCameraMatrix (*(MATRIX *)FAST_MEMORY(0x1F8000E0))
#define g_transposedCameraTranslation (*(VECTOR *)g_transposedCameraMatrix.translation)
#define SIN_AT(offset) (*(int16_t *)((uint8_t *)rcossin_tbl + (offset)))
#define COS_AT(offset) (*(int16_t *)((uint8_t *)rcossin_tbl + (offset) + 2))

#endif
