#include "game_functions.h"
#include "handler_tables.h"
#include "state_tables.h"

void RimblemenjiCore_Init(Model *self);
void RimblemenjiCore_TurnTowardTarget(Model *self);

/* 0x80103AC0 in DAT/ST2FT.BIN */
ModelFunc g_rimblemenjiCoreStates[] = {
    RimblemenjiCore_Init,
    RimblemenjiCore_TurnTowardTarget,
    DoNothing,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_rimblemenji_core_data[] = {
    {"DAT/ST2FT.BIN", (void *)&g_rimblemenjiCoreStates, sizeof(g_rimblemenjiCoreStates)},
    {"DAT/ST58T.BIN", (void *)&g_rimblemenjiCoreStates, sizeof(g_rimblemenjiCoreStates)},
    {0},
};
