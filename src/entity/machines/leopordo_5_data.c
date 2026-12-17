#include "leopordo_steps.h"
#include "state_tables.h"
#include "game_functions.h"
#include "leopordo_variant.h"
#include "scalar_types.h"

void Leopordo_ResetAndIdleUntilPlayerNear(Actor *self);
void Leopordo_WatchForPlayer(Actor *self);
void Leopordo_IdleUntilPlayerLeaves(Actor *self);
void Leopordo_SlowToStopAndChooseState(Actor *self);
void Leopordo_PlayAnimationThenChooseState(Actor *self);
void Leopordo_SettleAndCheckRider(Actor *self);
void Leopordo_WaitForAreaSignal(Actor *self);

/* 0x800F9490 in DAT/ST2901T.BIN */
ActorFunc g_leopordoSteps[] = {
    Leopordo_ResetAndIdleUntilPlayerNear, BonneTank_IdleUntilPlayerNear,     Leopordo_WatchForPlayer,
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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_leopordo_5_data[] = {
    {"DAT/ST2901T.BIN", (void *)&g_leopordoCollisionShape, sizeof(g_leopordoCollisionShape)},
    {"DAT/ST2901T.BIN", (void *)&g_leopordoModels, sizeof(g_leopordoModels)},
    {"DAT/ST2901T.BIN", (void *)&g_leopordoSteps, sizeof(g_leopordoSteps)},
    {"DAT/ST29T.BIN", (void *)&g_leopordoCollisionShape, sizeof(g_leopordoCollisionShape)},
    {"DAT/ST29T.BIN", (void *)&g_leopordoModels, sizeof(g_leopordoModels)},
    {"DAT/ST29T.BIN", (void *)&g_leopordoSteps, sizeof(g_leopordoSteps)},
    {"DAT/ST3BT.BIN", (void *)&g_leopordoCollisionShape, sizeof(g_leopordoCollisionShape)},
    {"DAT/ST3BT.BIN", (void *)&g_leopordoModels, sizeof(g_leopordoModels)},
    {"DAT/ST3BT.BIN", (void *)&g_leopordoSteps, sizeof(g_leopordoSteps)},
    {"DAT/ST3BT.BIN", (void *)&g_leopordoVariant1States, sizeof(g_leopordoVariant1States)},
    {0},
};
