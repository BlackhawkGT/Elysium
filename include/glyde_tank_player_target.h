#ifndef MML2_GLYDE_TANK_PLAYER_TARGET_H
#define MML2_GLYDE_TANK_PLAYER_TARGET_H
#include "entity.h"
#include "scalar_types.h"
int GetDistanceToPlayerTarget(Actor *self, EntityBody **target);
void GlydeTank_CheckPlayerAhead(Actor *self, int distance);
void GlydeTank_TurnTowardPlayer(Actor *entity);
void GlydeTank_GlydesBase_ChasePlayer(Actor *self);
void GlydeTank_GlydesBase_TurnQuarterFromTarget(Actor *entity);
uint32_t GlydeTank_IsInsideBounds(const EntityPosition *position);
void GlydeTank_CountDownRandomTimer(Actor *self);
void GlydeTank_UpdateAimState(Actor *self);
void GlydeTank_SpawnSmokePuffRing(Actor *self);
extern uint8_t g_glydeTankCooldownTimes[8];
extern uint8_t g_glydesBaseAGlydeTankCooldownTimes[8];
#endif
