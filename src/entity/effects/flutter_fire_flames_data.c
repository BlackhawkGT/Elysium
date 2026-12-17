#include "game_functions.h"
#include "handler_tables.h"
#include "state_tables.h"

void FlutterFireFlames_Init(Model *self);
void FlutterFireFlames_EmitParticlesBlinking(Model *self);
void FlutterFireFlames_EmitParticlesUntilGone(Model *self);
void NinoRuinsDoorKey_Init(Model *self);
void RuinsItemPickup_State0(Model *self);
void RuinsItemPickup_WaitToBeTaken(Model *self);

/* 0x800EF694 */
ModelFunc g_flutterFireFlamesStates[] = {
    FlutterFireFlames_Init,
    FlutterFireFlames_EmitParticlesBlinking,
    FlutterFireFlames_EmitParticlesUntilGone,
};

/* 0x80106C4C in DAT/ST14T.BIN */
ModelFunc g_ruinsItemPickupStates[] = {
    RuinsItemPickup_State0,
    RuinsItemPickup_WaitToBeTaken,
    RemoveModelState,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_flutter_fire_flames_data[] = {
    {"DAT/ST14T.BIN", (void *)&g_ruinsItemPickupStates, sizeof(g_ruinsItemPickupStates)},
    {"DAT/ST1ET.BIN", (void *)&g_flutterFireFlamesStates, sizeof(g_flutterFireFlamesStates)},
    {"DAT/ST28T.BIN", (void *)&g_ruinsItemPickupStates, sizeof(g_ruinsItemPickupStates)},
    {"DAT/ST2FT.BIN", (void *)&g_ruinsItemPickupStates, sizeof(g_ruinsItemPickupStates)},
    {0},
};
