#ifndef MML2_RIPPLE_SPARK_DRAWING_H
#define MML2_RIPPLE_SPARK_DRAWING_H

#include "entity.h"
#include "game_macros.h"
#include "libgte.h"
#include "random.h"
#include "angles.h"
#include "packet_tags.h"

#define TS(a) rcossin_tbl[((a) & ANGLE_MASK) * 2]
#define TC(a) *(rcossin_tbl + ((a) & ANGLE_MASK) * 2 + 1)

void RippleWeaponEffect_DrawSparkBurst(Unit *self);

#endif
