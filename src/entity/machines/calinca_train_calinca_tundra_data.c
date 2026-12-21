#include "calinca_train_scenes.h"
#include "handler_tables.h"
#include "state_tables.h"
#include "teisel_train_scenes.h"
#include "calinca_train_functions.h"
#include "game_functions.h"
#include "scalar_types.h"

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
