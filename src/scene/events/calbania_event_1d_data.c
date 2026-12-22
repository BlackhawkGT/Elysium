#include "event_timeline.h"
#include "game_functions.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent1D_PlacePlayerAndWalkForward(EventScene *scene);
void CalbaniaEvent1D_PosePlayerAndTalk(EventScene *scene);
void CalbaniaEvent1D_PosePlayerAndWait(EventScene *scene);
void CalbaniaEvent1D_PlayerTalks(EventScene *scene);
void CalbaniaEvent1D_PlayerTalksAndFinish(EventScene *scene);

/* 0x801086A0 in DAT/ST1F01T.BIN, DAT/ST1F02T.BIN and DAT/ST1FT.BIN */
EventStep g_calbaniaEvent1DTimeline[6] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, CalbaniaEvent1D_PlacePlayerAndWalkForward),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, CalbaniaEvent1D_PosePlayerAndTalk),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, CalbaniaEvent1D_PosePlayerAndWait),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, CalbaniaEvent1D_PlayerTalks),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, CalbaniaEvent1D_PlayerTalksAndFinish),
    EVENT_END,
};

void CalbaniaEvent1D_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);

/* 0x80108750 in DAT/ST1F01T.BIN */
EventSceneStepFunc g_calbaniaEvent1DSteps[] = {
    CalbaniaEvent1D_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace,
    CalbaniaEvent1D_RemoveTwinsAndFinish,
};
