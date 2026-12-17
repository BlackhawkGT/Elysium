#ifndef MML2_GLYDE_TANK_MOVEMENT_H
#define MML2_GLYDE_TANK_MOVEMENT_H

#include "scalar_types.h"
#include "state_tables.h"

struct Actor;

void GlydeTank_ResetSpeedsAndTimers(struct Actor *self);
void GlydeTank_InitMotion(struct Actor *self);
int GlydeTank_GetGroundPitch(struct Actor *self, int searchFloor);
int GlydeTank_GetGroundRoll(struct Actor *self, int searchFloor);
void GlydeTank_ChaseNearestTarget(struct Actor *self);
int GlydeTank_MoveToCellCenter(struct Actor *self, int speed, int turnRate);
void GlydeTank_SetHomeCell(Actor *self);
void GlydeTank_FaceTargetUntilClose(Actor *self);
void GlydeTank_Defeated(struct Actor *self);
void GlydeTank_Defeat(struct Actor *self);
void GlydeTank_UpdateMovementPhase(struct Actor *self);
void GlydeTank_TurnTowardNearestTarget(struct Actor *self);
uint32_t GlydeTank_MoveAndFollowGround(struct Actor *self);
extern ActorFunc g_glydeTankSteps[];

#define TANK_NO_THROTTLE 0x01
#define TANK_TOP_SPEED_LEVEL 0x20

#endif
