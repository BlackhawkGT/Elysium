#include "calinca_event_73_steps.h"
#include "scalar_types.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void CalincaEvent73_Part0Cue0(EventScene *scene);
void CalincaEvent73_Part0Cue1(EventScene *scene);
void CalincaEvent73_Part0Cue2(EventScene *scene);
void WalkPlayerSlowlyThroughDoor(struct EventScene *scene);
void CalincaEvent73_Part1Cue0(EventScene *scene);
void CalincaEvent73_Part1Cue1(EventScene *scene);
void CalincaEvent73_Part1Cue2(EventScene *scene);
void CalincaEvent73_Part1Cue3(EventScene *scene);
void CalincaEvent73_Part1Cue4(EventScene *scene);

/* 0x800ECFBC */
EventStep g_calincaEvent73Timeline[10] = {
    EVENT_STEP(0, 0, 9, CalincaEvent73_Part0Cue0),
    EVENT_STEP(0, 1, 17, CalincaEvent73_Part0Cue1),
    EVENT_STEP(0, 2, 17, CalincaEvent73_Part0Cue2),
    EVENT_STEP(0, 3, 30, WalkPlayerSlowlyThroughDoor),
    EVENT_STEP(1, 0, EVENT_UNTIL_TOLD, CalincaEvent73_Part1Cue0),
    EVENT_STEP(1, 1, EVENT_UNTIL_TOLD, CalincaEvent73_Part1Cue1),
    EVENT_STEP(1, 2, EVENT_UNTIL_TOLD, CalincaEvent73_Part1Cue2),
    EVENT_STEP(1, 3, EVENT_UNTIL_TOLD, CalincaEvent73_Part1Cue3),
    EVENT_STEP(1, 4, EVENT_UNTIL_TOLD, CalincaEvent73_Part1Cue4),
    EVENT_END,
};

/* 0x800ED060 */
signed char g_calincaEvent73DoorDirections[8] = {
    -1, 0, 1, 0, -1, 0, 0, 0,
};

void CalincaEvent73_PlaceDoorAndPlayer(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);

/* 0x800ED054 */
EventSceneStepFunc g_calincaEvent73Steps[] = {
    CalincaEvent73_PlaceDoorAndPlayer,
    RunEventTimelineAndAnimatePlayerFace,
    CalincaEvent73_ChangeStageAndUnlockDoors,
};
