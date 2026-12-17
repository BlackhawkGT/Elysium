#ifndef MML2_ROLL_ABANDONED_MINE_H
#define MML2_ROLL_ABANDONED_MINE_H

#include "collision_shape.h"
#include "entity.h"
#include "roll.h"
#include "state_tables.h"

typedef void (*RollTalkerFunc)(Actor *self, RollTalkerData *data);

extern CollisionShape g_rollAbandonedMineCollisionShape;
extern CollisionCylinder g_rollAbandonedMineExtraCollisionShapes[1];
extern ActorDataFunc g_rollAbandonedMineStates[3];
extern RollTalkerFunc g_rollAbandonedMineTalkerSteps[];
extern RollTalkerFunc g_rollAbandonedMineWalkerSteps[];

void Roll_AbandonedMine_RunTalkerOrWalkerSteps(Actor *self, void *context);

#endif
