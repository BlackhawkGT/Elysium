#include "state_tables.h"
#include "scalar_types.h"

void Roll_CalincaTundra_Init(Actor *self);
void Roll_CalincaTundra_RunFollowStep(Actor *self);
void Roll_CalincaTundra_HitPlayerWhenLifted(Actor *self);
void Roll_CalincaTundra_RunKnockedOutStep(Actor *self);

/* 0x800F0F14 */
ActorFunc g_rollCalincaTundraStates[] = {
    Roll_CalincaTundra_Init,
    Roll_CalincaTundra_RunFollowStep,
    Roll_CalincaTundra_HitPlayerWhenLifted,
    Roll_CalincaTundra_RunKnockedOutStep,
};

void Roll_CalincaTundra_WaitNearPlayer(Actor *self);
void Roll_CalincaTundra_WalkAfterPlayer(Actor *self);
void Roll_CalincaTundra_RunAfterPlayer(Actor *self);
void Roll_CalincaTundra_WanderUntilPlayerSeen(Actor *self);
void Roll_CalincaTundra_TalkToPlayer(Actor *self);
void Roll_CalincaTundra_FallToFloor(Actor *self);
void Roll_CalincaTundra_KnockedFlying(Actor *self);
void Roll_CalincaTundra_FlinchFromHit(Actor *self);
void Roll_CalincaTundra_ShakeOffWater(Actor *self);

/* 0x800F0F24 */
ActorFunc g_rollCalincaTundraFollowSteps[] = {
    Roll_CalincaTundra_WaitNearPlayer,        Roll_CalincaTundra_WalkAfterPlayer, Roll_CalincaTundra_RunAfterPlayer,
    Roll_CalincaTundra_WanderUntilPlayerSeen, Roll_CalincaTundra_TalkToPlayer,    Roll_CalincaTundra_FallToFloor,
    Roll_CalincaTundra_KnockedFlying,         Roll_CalincaTundra_FlinchFromHit,   Roll_CalincaTundra_ShakeOffWater,
};

/* 0x800F0F08 */
CollisionCylinder g_rollCalincaTundraExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};
