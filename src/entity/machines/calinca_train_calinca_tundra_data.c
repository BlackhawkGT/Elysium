#include "calinca_train_functions.h"
#include "calinca_train_scenes.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "teisel_train_scenes.h"

void CalincaTrain_TrainScenes_Init(Model *self, void *data, EventScene *scene);
void CalincaTrain_TrainScenes_RunAction(Model *self, void *track, EventScene *scene);

/* 0x800EEE10 in DAT/ST5301T.BIN */
ModelDataSceneFunc g_calincaTrainTrainScenesStates[] = {
    CalincaTrain_TrainScenes_Init,
    CalincaTrain_TrainScenes_RunAction,
};

void CalincaTrain_TrainScenes_BackAwayOnCue(Model *self, void *data, EventScene *scene);

/* 0x800EEE18 in DAT/ST5301T.BIN */
ModelDataSceneFunc g_calincaTrainTrainScenesSteps[] = {
    0,
    0,
    CalincaTrain_TrainScenes_BackAwayOnCue,
    0,
};

/* 0x800F2CB8 */
ModelFunc g_calincaTrainYosyonkeStates[] = {
    CalincaTrain_YosyonkeCity_Init,
    DoNothing,
    RemoveModelState,
};

/* 0x800FD9F8 */
int16_t g_calincaTrainPauseTimes[6] = {
    750, 600, 450, 600, 450, 0,
};

/* 0x800FDA10 */
int16_t g_calincaTrainSwitchDelays[4] = {
    60,
    30,
    45,
    75,
};

/* 0x800FD9EC */
int16_t g_calincaTrainLapEndPauseTimes[6] = {
    750, 600, 450, 600, 450, 0,
};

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

/* 0x800FDA04 */
int16_t g_calincaTrainStopTimes[6] = {
    750, 600, 450, 600, 450, 0,
};
