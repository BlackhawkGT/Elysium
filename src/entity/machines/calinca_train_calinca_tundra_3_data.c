#include "state_tables.h"

void CalincaTrain_CalincaTundra_WaitToStart(Model *self);
void CalincaTrain_CalincaTundra_CruiseUntilSignalClears(Model *self);
void CalincaTrain_CalincaTundra_CatchUp(Model *self);
void CalincaTrain_CalincaTundra_CruiseUntilTimeUp(Model *self);
void CalincaTrain_CalincaTundra_FallBack(Model *self);
void CalincaTrain_CalincaTundra_CruiseUntilBossPhaseChange(Model *self);
void CalincaTrain_CalincaTundra_CatchUpAndHold(Model *self);
void CalincaTrain_CalincaTundra_CatchUpAndSwitchGap(Model *self);
void CalincaTrain_CalincaTundra_FallBackAndSwitchGap(Model *self);
void CalincaTrain_CalincaTundra_SmokeAndRollToStop(Model *self);

/* 0x800FD9C0 in DAT/ST0E01T.BIN */
ModelFunc g_calincaTrainCalincaTundraSteps[] = {
    CalincaTrain_CalincaTundra_WaitToStart,
    CalincaTrain_CalincaTundra_CruiseUntilSignalClears,
    CalincaTrain_CalincaTundra_CatchUp,
    CalincaTrain_CalincaTundra_CruiseUntilTimeUp,
    CalincaTrain_CalincaTundra_FallBack,
    CalincaTrain_CalincaTundra_CruiseUntilTimeUp,
    CalincaTrain_CalincaTundra_CruiseUntilBossPhaseChange,
    CalincaTrain_CalincaTundra_CatchUpAndHold,
    CalincaTrain_CalincaTundra_CatchUpAndSwitchGap,
    CalincaTrain_CalincaTundra_FallBackAndSwitchGap,
    CalincaTrain_CalincaTundra_SmokeAndRollToStop,
};
