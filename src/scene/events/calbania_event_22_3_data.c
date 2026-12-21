#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent22_StartAndHidePlayer(EventScene *scene);
void RunEventTimelineFastFadeOnSkip_NoCueCheck(EventScene *scene);
void CalbaniaEvent22_ChangeMapPiecesAndFinish(EventScene *scene);

/* 0x80102F44 in DAT/ST3001T.BIN */
EventSceneStepFunc g_calbaniaEvent22Steps[] = {
    CalbaniaEvent22_StartAndHidePlayer,
    RunEventTimelineFastFadeOnSkip_NoCueCheck,
    CalbaniaEvent22_ChangeMapPiecesAndFinish,
};
