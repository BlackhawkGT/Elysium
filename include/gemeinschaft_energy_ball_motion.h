#ifndef MML2_GEMEINSCHAFT_ENERGY_BALL_MOTION_H
#define MML2_GEMEINSCHAFT_ENERGY_BALL_MOTION_H
#include "angles.h"
#include "entity.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gemeinschaft_energy_ball_work.h"
#include "libgte.h"
#include "models_misc.h"
#include "random.h"
#include "weapon_functions.h"
typedef union GemeinschaftEnergyBallMatrix {
    MATRIX matrix;
    MatrixCopy words;
} GemeinschaftEnergyBallMatrix;
void GemeinschaftEnergyBall_DrawSprite(Model *self);
void GemeinschaftEnergyBall_DrawSpriteAt(Model *self, const int16_t *position, signed char index);
#endif
