#ifndef MML2_SERA_RAY_DRAWING_H
#define MML2_SERA_RAY_DRAWING_H

#include "angles.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "libgte.h"
#include "map_render_state.h"
#include "sky_effects.h"
#include "packet_tags.h"
#include "random.h"
#include "sera_particle_work.h"

#define SERA_SIN(angle) rcossin_tbl[((angle) & ANGLE_MASK) * 2]
#define SERA_COS(angle) *(rcossin_tbl + ((angle) & ANGLE_MASK) * 2 + 1)

#endif
