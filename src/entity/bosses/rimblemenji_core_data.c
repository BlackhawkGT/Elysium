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
