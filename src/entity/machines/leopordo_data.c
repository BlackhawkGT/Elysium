#include "entity_helpers.h"
#include "game_functions.h"
#include "leopordo_steps.h"
#include "leopordo_variant.h"
#include "scalar_types.h"
#include "state_tables.h"

void Leopordo_Init(Actor *self);
void Leopordo_RunVariantAndSmoke(Actor *self);

/* 0x800F9474 in DAT/ST2901T.BIN */
ActorFunc g_leopordoStates[] = {
    Leopordo_Init,
    Leopordo_RunVariantAndSmoke,
    Leopordo_DieOnce,
    RemoveActorState,
};

/* 0x800F94B0 in DAT/ST2901T.BIN */
uint8_t g_leopordoShotPauses[4] = {
    20,
    8,
    8,
    0,
};

void Leopordo_ResetAndIdleUntilPlayerNear(Actor *self);
void Leopordo_WatchForPlayer(Actor *self);
void Leopordo_IdleUntilPlayerLeaves(Actor *self);
void Leopordo_SlowToStopAndChooseState(Actor *self);
void Leopordo_PlayAnimationThenChooseState(Actor *self);
void Leopordo_SettleAndCheckRider(Actor *self);
void Leopordo_WaitForAreaSignal(Actor *self);

/* 0x800F9490 in DAT/ST2901T.BIN */
ActorFunc g_leopordoSteps[] = {
    Leopordo_ResetAndIdleUntilPlayerNear, Leopordo_IdleUntilPlayerNear,      Leopordo_WatchForPlayer,
    Leopordo_IdleUntilPlayerLeaves,       Leopordo_SlowToStopAndChooseState, Leopordo_PlayAnimationThenChooseState,
    Leopordo_SettleAndCheckRider,         Leopordo_WaitForAreaSignal,
};

/* 0x800FE820 */
ActorFunc g_leopordoVariant1States[] = {
    Leopordo_Variant1_Init,
    DoNothing,
};

/* 0x800F945C in DAT/ST2901T.BIN */
/* Nothing reads the second box. */
CollisionShape g_leopordoCollisionShape[2] = {
    { -192, 192, -128, 0, -192, 192 },
    { -64, 64, -64, 64, -64, 64 },
};

/* 0x800F9484 in DAT/ST29T.BIN */
uint8_t g_leopordoModels[8] = {
    0, 0, 0, 0, 1, 0, 0, 0,
};

/* 0x800F94B4 in DAT/ST2901T.BIN */
uint8_t g_leopordoMoveTimings[16] = {
    32, 30, 32, 30, 32, 60, 0, 0, 64, 15, 64, 15, 124, 30, 0, 0,
};

/* 0x800F9444 in DAT/ST2901T.BIN */
uint8_t g_leopordoSightDelays[24] = {
    90, 120, 90, 60, 90, 120, 90, 60, 90, 60, 90, 120, 90, 30, 90, 120, 241, 22, 241, 21, 239, 22, 0, 0,
};

/* 0x800F9424 in DAT/ST2901T.BIN */
uint8_t g_leopordoTurnDelays[16] = {
    60, 45, 60, 75, 60, 45, 60, 75, 45, 60, 30, 60, 75, 60, 30, 60,
};
