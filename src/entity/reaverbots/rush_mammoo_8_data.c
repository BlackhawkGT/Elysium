#include "state_tables.h"
#include "collision_shape.h"
#include "rush_mammoo_debris_spots.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_rush_mammoo_8_data[] = {
    {"DAT/ST1D01T.BIN", (void *)&g_rushMammooCollisionShape, sizeof(g_rushMammooCollisionShape)},
    {"DAT/ST1D01T.BIN", (void *)&g_rushMammooDebrisSpots, sizeof(g_rushMammooDebrisSpots)},
    {"DAT/ST1D01T.BIN", (void *)&g_rushMammooFightSteps, sizeof(g_rushMammooFightSteps)},
    {"DAT/ST1DT.BIN", (void *)&g_rushMammooCollisionShape, sizeof(g_rushMammooCollisionShape)},
    {"DAT/ST1DT.BIN", (void *)&g_rushMammooDebrisSpots, sizeof(g_rushMammooDebrisSpots)},
    {"DAT/ST1DT.BIN", (void *)&g_rushMammooFightSteps, sizeof(g_rushMammooFightSteps)},
    {0},
};
