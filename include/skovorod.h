#ifndef MML2_SKOVOROD_H
#define MML2_SKOVOROD_H

#include "angles.h"
#include "entity_pool_updates.h"
#include "flag_names.h"
#include "models_misc.h"
#include "player.h"
#include "struct_copies.h"
#include "world_units.h"
#include "entity.h"
#include "entity_stats.h"
#include "game_functions.h"
#include "game_globals.h"
#include "collision_shape.h"

extern CollisionShape g_skovorodCollisionShape;
extern CollisionCylinder g_skovorodExtraCollisionShapes[];

extern ModelFunc g_skovorodStates[3];
extern ModelFunc g_skovorodRockSteps[2];
extern int16_t g_skovorodDamagedShipSmokeSpots[3][4];

unsigned Skovorod_SpawnDamagedShipSmoke(Model *self, int16_t *spot);

#endif
