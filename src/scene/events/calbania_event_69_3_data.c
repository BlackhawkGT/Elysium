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

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_69_3_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent69Steps, sizeof(g_calbaniaEvent69Steps)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent69Steps, sizeof(g_calbaniaEvent69Steps)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent69Steps, sizeof(g_calbaniaEvent69Steps)},
    {0},
};
