#include "calinca_event_73_steps.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void CalincaEvent73_PlaceDoorAndPlayer(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);

/* 0x800ED054 */
EventSceneStepFunc g_calincaEvent73Steps[] = {
    CalincaEvent73_PlaceDoorAndPlayer,
    RunEventTimelineAndAnimatePlayerFace,
    CalincaEvent73_ChangeStageAndUnlockDoors,
};
