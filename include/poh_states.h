#ifndef MML2_POH_STATES_H
#define MML2_POH_STATES_H

#include "entity.h"
#include "state_tables.h"

extern ActorFunc g_pohSmallFormSteps[8];
extern ActorFunc g_pohStates[5];
extern ActorFunc g_pohVariant1States[5];
extern ActorFunc g_pohVariant1SmallFormSteps[7];
extern ActorFunc g_pohLargeFormSteps[8];
extern ActorFunc g_pohVariant1LargeFormSteps[8];
extern ActorFunc g_pohVariant1MoveVariants[3];

uint32_t Poh_ApplyDamage(Actor *self);
void SetPohHitCapsules(Actor *self, int form);
int Poh_FollowFloor(Actor *self);
void Poh_PickHeadingTowardPlayer(Actor *self, uint32_t playerDistance);
void Poh_PickMoveDirection(Actor *self, uint32_t unusedDistance);
void Poh_ApplyMoveFlags(Actor *self, int distance);

#endif
