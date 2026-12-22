#include "collision_shape.h"
#include "entity_helpers.h"
#include "quailbon_target_cells.h"
#include "rush_mammoo_debris_spots.h"
#include "rush_mammoo_update.h"
#include "scalar_types.h"
#include "state_tables.h"

void RushMammoo_Init(Actor *self);
void RushMammoo_Fight(Actor *self);

/* 0x800FCD70 in DAT/ST1D01T.BIN */
ActorFunc g_rushMammooStates[] = {
    RushMammoo_Init,
    RushMammoo_Fight,
    RemoveActorState,
};

/* 0x800FA07C */
QuailbonTargetCell g_quailbonTargetCells[16] = {
    { 0, 4 }, { 1, 4 }, { 2, 6 }, { 2, 5 }, { 0, 4 }, { 1, 4 }, { 2, 6 }, { 2, 5 },
    { 3, 2 }, { 2, 0 }, { 2, 1 }, { 6, 2 }, { 4, 2 }, { 3, 0 }, { 3, 1 }, { 6, 2 },
};

void RushMammoo_WaitRandomTime(Actor *self);
void RushMammoo_ApproachUntilAttackChance(Actor *self);
void RushMammoo_ApproachThenPickMove(Actor *self);
void RushMammoo_PauseThenChooseReaction(Actor *self);
void RushMammoo_Wander(Actor *self);
void RushMammoo_ReturnToArenaCenter(Actor *self);
void RushMammoo_CryAndCharge(Actor *self);
void RushMammoo_RecoilFromWall(Actor *self);
void RushMammoo_ShortCharge(Actor *self);
void RushMammoo_StopCharge(Actor *self);
void RushMammoo_ChooseAttackByDistance(Actor *self);
void RushMammoo_LobProjectiles(Actor *self);
void RushMammoo_JumpAndStomp(Actor *self);
void RushMammoo_FireBeam(Actor *self);
void RushMammoo_Stagger(Actor *self);
void RushMammoo_SmokeFromBrokenPart(Actor *self);
void RushMammoo_LongCharge(Actor *self);
void RushMammoo_FireBeamVolleys(Actor *self);
void RushMammoo_ExplodeAfterDefeat(Actor *self);

/* 0x800FCD7C in DAT/ST1D01T.BIN */
ActorFunc g_rushMammooFightSteps[] = {
    RushMammoo_WaitRandomTime,
    RushMammoo_ApproachUntilAttackChance,
    RushMammoo_ApproachThenPickMove,
    RushMammoo_PauseThenChooseReaction,
    RushMammoo_Wander,
    RushMammoo_ReturnToArenaCenter,
    RushMammoo_CryAndCharge,
    RushMammoo_RecoilFromWall,
    RushMammoo_ShortCharge,
    RushMammoo_StopCharge,
    RushMammoo_ChooseAttackByDistance,
    RushMammoo_LobProjectiles,
    RushMammoo_JumpAndStomp,
    RushMammoo_FireBeam,
    RushMammoo_Stagger,
    RushMammoo_SmokeFromBrokenPart,
    RushMammoo_LongCharge,
    RushMammoo_FireBeamVolleys,
    RushMammoo_ExplodeAfterDefeat,
};

/* 0x800FCDC8 */
CollisionShape g_rushMammooCollisionShape[1] = {
    { -255, 255, -512, -96, -255, 255 },
};

/* 0x800FCDD4 */
RushMammooDebrisTable g_rushMammooDebrisSpots = {
    { { 63, 67 }, { 66, 67 }, { 70, 71 }, { 69, 75 }, { 64, 79 }, { 60, 75 }, { 59, 71 }, { 58, 68 } },
};
