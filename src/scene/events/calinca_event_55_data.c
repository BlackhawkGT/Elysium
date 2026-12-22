#include "scene_event_steps.h"
#include "state_tables.h"

void CalincaEvent55_StartEntityDescent(EventScene *scene);
void CalincaEvent55_LowerEntityToLanding(EventScene *scene);
void CalincaEvent55_ChangeStageAndFinish(EventScene *scene);

/* 0x800F4DD4 */
EventSceneStepFunc g_calincaEvent55Steps[] = {
    CalincaEvent55_StartEntityDescent,
    CalincaEvent55_LowerEntityToLanding,
    CalincaEvent55_ChangeStageAndFinish,
};
