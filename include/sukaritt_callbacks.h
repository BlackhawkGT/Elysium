#ifndef MML2_SUKARITT_CALLBACKS_H
#define MML2_SUKARITT_CALLBACKS_H

#include "entity.h"

void Sukaritt_TestMoveDirections(Actor *self, uint32_t heading);
int Sukaritt_TakeDamage(Actor *self);
uint32_t Sukaritt_MoveWithCollision(Actor *self);

extern int16_t g_sukarittLookSpots[16];
extern int16_t g_sukarittEscapeTurns[16];
extern ActorFunc g_sukarittStates[];
extern ActorFunc g_sukarittRoamSteps[9];
#define g_lastModel (g_models[63])

#define SUKARITT_CONTACT_WALL_X 0x1
#define SUKARITT_CONTACT_WALL_Z 0x2
#define SUKARITT_IGNORES_HITS 0x2
#define SUKARITT_IGNORES_WALLS 0x4
#define SUKARITT_NO_FALL 0x8
/* Set while knocked, carried, thrown or falling: walls turn it around and the map move does not land it. */
#define SUKARITT_BOUNCES 0x40

#include "game_globals.h"
#endif
