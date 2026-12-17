#include "game_functions.h"
#include "handler_tables.h"
#include "state_tables.h"

void CalincaRuinsAppearingFloor_Init(Model *self);
void CalincaRuinsAppearingFloor_AppearOnFlag(Model *self);

/* 0x80103AA8 */
ModelFunc g_calincaRuinsAppearingFloorStates[] = {
    CalincaRuinsAppearingFloor_Init,
    CalincaRuinsAppearingFloor_AppearOnFlag,
    DoNothing,
    RemoveModelState,
};
