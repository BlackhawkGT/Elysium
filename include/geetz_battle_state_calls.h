#ifndef MML2_GEETZ_BATTLE_STATE_CALLS_H
#define MML2_GEETZ_BATTLE_STATE_CALLS_H
#include "state_tables.h"
extern ActorFunc g_geetzBattleFlightSteps[6];
void GeetzBattle_ClampDistanceToPlayer(Actor *self);
void GeetzBattle_UpdateSidePartPoints(Actor *self);
void GeetzBattle_TakeDamage(Actor *self);
void GeetzBattle_SetHitShapes(Actor *self);
void GeetzBattle_SpawnRisingSmokePairEvery10Frames(Actor *self);
void GeetzBattle_SpawnRisingSmokeRandomlyEvery10Frames(Actor *self);
#endif
