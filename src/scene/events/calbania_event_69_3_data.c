#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent69_LoadVoiceAndStart(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void CalbaniaEvent69_FadeOutAndChangeStage(EventScene *scene);

/* 0x80108F30 in DAT/ST1F01T.BIN */
EventSceneStepFunc g_calbaniaEvent69Steps[] = {
    CalbaniaEvent69_LoadVoiceAndStart,
    RunEventTimelineDimOnSkip,
    CalbaniaEvent69_FadeOutAndChangeStage,
};
