#include "drache_small_steps.h"
#include "entity_pool_updates.h"
#include "game_functions.h"
#include "state_tables.h"
#include "drache_ships.h"
#include "effect_functions.h"
#include "entity_state_dispatch.h"
#include "handler_tables.h"
#include "scalar_types.h"

void BonneDrache_SaulKada_StartFlyby(Model *self);
void BonneDrache_SaulKada_RockBeforeFlyby(Model *self);
void BonneDrache_SaulKada_StartHovering(Model *self);
void BonneDrache_SaulKada_FlyInFrontOrBehindPlayer(Model *self);
void BonneDrache_SaulKada_DescendIntoArea(Model *self);
void BonneDrache_SaulKada_DescendAbovePlayer(Model *self);
void BonneDrache_SaulKada_WaitForPlayer(Model *self);
void BonneDrache_SaulKada_WaitForPlayerThenStrafe(Model *self);
void BonneDrache_SaulKada_ClimbAway(Model *self);
void BonneDrache_SaulKada_FlyInUntilNearPlayer(Model *self);
void BonneDrache_SaulKada_FireWhileLeaving(Model *self);
void BonneDrache_SaulKada_ClimbAwayAndRemove(Model *self);
void BonneDrache_SaulKada_TurnBack(Model *self);
void BonneDrache_SaulKada_CruiseThenAttack(Model *self);
void BonneDrache_SaulKada_Cruise(Model *self);

/* 0x800FB470 */
ModelFunc g_bonneDracheSaulKadaSteps[] = {
    BonneDrache_SaulKada_StartFlyby,       BonneDrache_SaulKada_FlybyAndFire,
    BonneDrache_SaulKada_RockBeforeFlyby,  BonneDrache_SaulKada_StartHovering,
    BonneDrache_SaulKada_HoverAndFire,     BonneDrache_SaulKada_FlyInFrontOrBehindPlayer,
    BonneDrache_SaulKada_DescendIntoArea,  BonneDrache_SaulKada_DescendAbovePlayer,
    BonneDrache_SaulKada_WaitForPlayer,    BonneDrache_SaulKada_WaitForPlayerThenStrafe,
    BonneDrache_SaulKada_ClimbAway,        BonneDrache_SaulKada_FlyInUntilNearPlayer,
    BonneDrache_SaulKada_FireWhileLeaving, BonneDrache_SaulKada_ClimbAwayAndRemove,
    BonneDrache_SaulKada_TurnBack,         BonneDrache_SaulKada_CruiseThenAttack,
    BonneDrache_SaulKada_Cruise,
};

void BonneDrache_SulphurBottom_Init(Model *self);
void BonneDrache_SulphurBottom_SpiralDown(Model *self);
void BonneDrache_Pokte_DescendAndHover(Model *self, BonneDracheData *data);
void BonneDrache_Pokte_BobUpAndDown(Model *self, BonneDracheData *data);
void BonneDrache_Pokte_BobUpAndDown2(Model *self, BonneDracheData *data);
void BonneDrache_Pokte_HoverThenRise(Model *self, BonneDracheData *data, EventScene *scene);
void BonneDrache_Pokte_RiseAndFlyOff(Model *self, BonneDracheData *data, EventScene *scene);

/* 0x800F9794 */
ModelFunc g_bonneDracheSulphurBottomStates[] = {
    BonneDrache_SulphurBottom_Init,
    BonneDrache_SulphurBottom_SpiralDown,
    RemoveModelState,
};

/* 0x800FA284 in DAT/ST2502T.BIN */
Handler g_bonneDrachePokteSteps[] = {
    0,
    0,
    0,
    0,
    0,
    BonneDrache_Pokte_DescendAndHover,
    BonneDrache_Pokte_BobUpAndDown,
    BonneDrache_Pokte_BobUpAndDown2,
    0,
    BonneDrache_Pokte_HoverThenRise,
    BonneDrache_Pokte_RiseAndFlyOff,
    0,
};

void BonneDrache_SulphurBottomSpinner_Init(Model *self);
void BonneDrache_SulphurBottomSpinner_Fly(Model *self);
void BonneDrache_SulphurBottomSpinner_Remove(Model *self);

/* 0x800F97A0 */
ModelFunc g_bonneDracheSpinnerStates[] = {
    BonneDrache_SulphurBottomSpinner_Init,
    BonneDrache_SulphurBottomSpinner_Fly,
    BonneDrache_SulphurBottomSpinner_Remove,
};

/* 0x800F56DC */
CollisionShape g_bonneDracheGrampsShipSceneCollisionShape = {
    -32, 32, -32, 32, -32, 32,
};

/* 0x800FB4D4 */
uint8_t g_bonneDracheBurstLengths[16] = {
    15, 30, 15, 8, 15, 30, 15, 30, 30, 15, 30, 15, 30, 15, 30, 15,
};

/* 0x800FB4E4 */
uint8_t g_bonneDracheBurstPauses[16] = {
    30, 30, 60, 30, 15, 30, 15, 30, 30, 15, 30, 15, 30, 15, 30, 15,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_bonne_drache_saul_kada_data[] = {
    {"DAT/ST2502T.BIN", (void *)&g_bonneDrachePokteSteps, sizeof(g_bonneDrachePokteSteps)},
    {"DAT/ST25T.BIN", (void *)&g_bonneDrachePokteSteps, sizeof(g_bonneDrachePokteSteps)},
    {"DAT/ST3AT.BIN", (void *)&g_bonneDracheGrampsShipSceneCollisionShape, sizeof(g_bonneDracheGrampsShipSceneCollisionShape)},
    {"DAT/ST48T.BIN", (void *)&g_bonneDracheBurstLengths, sizeof(g_bonneDracheBurstLengths)},
    {"DAT/ST48T.BIN", (void *)&g_bonneDracheBurstPauses, sizeof(g_bonneDracheBurstPauses)},
    {"DAT/ST48T.BIN", (void *)&g_bonneDracheSaulKadaSteps, sizeof(g_bonneDracheSaulKadaSteps)},
    {"DAT/ST4BT.BIN", (void *)&g_bonneDracheSpinnerStates, sizeof(g_bonneDracheSpinnerStates)},
    {"DAT/ST4BT.BIN", (void *)&g_bonneDracheSulphurBottomStates, sizeof(g_bonneDracheSulphurBottomStates)},
    {0},
};
