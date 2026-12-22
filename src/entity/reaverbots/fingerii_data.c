#include "collision_shape.h"
#include "entity_variant_dispatch.h"
#include "fingerii.h"
#include "fingerii_abandoned_mine_controller.h"
#include "fingerii_calbania_controller.h"
#include "fingerii_calbania_steps.h"
#include "scalar_types.h"
#include "state_tables.h"

void Fingerii_InitFacingPlayer(Actor *self, FingeriiRisingData *data);
void Fingerii_RunVariantState(Actor *self, FingeriiRisingData *data);
void Fingerii_DieAndDropPickups(Actor *self, FingeriiRisingData *data);
void Fingerii_RunVariantState_FacePlayerInPlace(Actor *self, FingeriiRisingData *data);
void Fingerii_RunVariantState_AdvanceWhenPlayerNear(Actor *self, FingeriiRisingData *data);
void Fingerii_RunVariantState_WalkTowardPlayer(Actor *self, FingeriiRisingData *data);
void Fingerii_RunVariantState_RiseAndWatchPlayer(Actor *self, FingeriiRisingData *data);

/* 0x80100B5C in DAT/ST0FT.BIN */
FingeriiVariantFunc g_fingeriiStates[] = {
    Fingerii_InitFacingPlayer,
    Fingerii_RunVariantState,
    Fingerii_DieAndDropPickups,
};

/* 0x80100B68 in DAT/ST0FT.BIN */
FingeriiVariantFunc g_fingeriiVariants[] = {
    Fingerii_RunVariantState_FacePlayerInPlace,
    Fingerii_RunVariantState_AdvanceWhenPlayerNear,
    Fingerii_RunVariantState_WalkTowardPlayer,
    Fingerii_RunVariantState_RiseAndWatchPlayer,
};

void Fingerii_CalbaniaPlains_SinkIntoGround(Actor *self);
void Fingerii_CalbaniaPlains_ExplodeAndDropPickups(Actor *self);

/* 0x800FFFBC */
ActorFunc g_fingeriiCalbaniaPlainsExitSteps[] = {
    Fingerii_CalbaniaPlains_SinkIntoGround,
    Fingerii_CalbaniaPlains_ExplodeAndDropPickups,
};

void Fingerii_CalbaniaPlains_RiseFromGround(Actor *self);
void Fingerii_CalbaniaPlains_FacePlayer(Actor *self);
void Fingerii_CalbaniaPlains_WalkTowardPlayer(Actor *self);
void Fingerii_CalbaniaPlains_GlowWhilePlayerNear(Actor *self);
void Fingerii_CalbaniaPlains_ThrowEnergyBalls(Actor *self);
void Fingerii_CalbaniaPlains_Flinch(Actor *self);

/* 0x800FFFA4 */
ActorFunc g_fingeriiCalbaniaPlainsSteps[] = {
    Fingerii_CalbaniaPlains_RiseFromGround,   Fingerii_CalbaniaPlains_FacePlayer,
    Fingerii_CalbaniaPlains_WalkTowardPlayer, Fingerii_CalbaniaPlains_GlowWhilePlayerNear,
    Fingerii_CalbaniaPlains_ThrowEnergyBalls, Fingerii_CalbaniaPlains_Flinch,
};

/* 0x800FFFC4 */
CollisionShape g_fingeriiCalbaniaPlainsCollisionShape = { -64, 64, -512, 0, -64, 64 };

/* 0x80100BC8 in DAT/ST0FT.BIN */
uint8_t g_fingeriiModelVariants[8] = {
    1, 3, 255, 2, 5, 4, 0, 0,
};

/* 0x800FFFD0 */
uint8_t g_fingeriiCalbaniaPlainsModelVariants[8] = {
    255, 255, 0, 255, 255, 0, 0, 0,
};

void Fingerii_CalbaniaPlains_Init(Actor *self);
void Fingerii_CalbaniaPlains_RunStep(Actor *self);
void Fingerii_CalbaniaPlains_RunExitStep(Actor *self);

/* 0x800FFF98 */
ActorFunc g_fingeriiCalbaniaPlainsStates[] = {
    Fingerii_CalbaniaPlains_Init,
    Fingerii_CalbaniaPlains_RunStep,
    Fingerii_CalbaniaPlains_RunExitStep,
};
