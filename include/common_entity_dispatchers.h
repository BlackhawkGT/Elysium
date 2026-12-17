#ifndef MML2_COMMON_ENTITY_DISPATCHERS_H
#define MML2_COMMON_ENTITY_DISPATCHERS_H

#include "effect_functions.h"
#include "player_status_particle_work.h"
#include "state_tables.h"

typedef void (*UnitDataFunc)(void *, void *);

extern ModelFunc g_rubbleChunkCarriedSteps[];
extern void (*g_explosionStates[2])(struct Model *, struct ExplosionWork *);
extern void (*g_hitSparksStates[])(Model *self, uint8_t *sparks);
extern PlayerStatusParticleFunc g_playerStatusParticlesStates[3];
/* The code that reads this is linked into several files, and each of them defines its own table under this name. */
extern UnitFunc g_spriteUnitStates[];
extern UnitFunc g_stage00SpriteUnitStates[];
extern UnitFunc g_kitoVillageSpriteUnitStates[];
extern void (*g_colorBurstUnitStates[])(Unit *self, uint8_t *data);

#endif
