#include "scene_event_steps.h"
#include "entity_spawn.h"
#include "player.h"

void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoEvent36_StartAndPlayVoice(EventScene *scene);
void NinoEvent36_ChangeStageAndFinish(EventScene *scene);

/* 0x80107D40 in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
EventSceneStepFunc g_ninoEvent36Steps[3] = {
    NinoEvent36_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace,
    NinoEvent36_ChangeStageAndFinish,
};

/* JP 0x80107D4C; US 0x80107D70 in DAT/ST1703T.BIN */
EntitySpawn g_ninoEvent39Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x04, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 0, -14336, 8192, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_36_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent36Steps, sizeof(g_ninoEvent36Steps)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39Slot0Spawn, sizeof(g_ninoEvent39Slot0Spawn)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent36Steps, sizeof(g_ninoEvent36Steps)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39Slot0Spawn, sizeof(g_ninoEvent39Slot0Spawn)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent36Steps, sizeof(g_ninoEvent36Steps)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39Slot0Spawn, sizeof(g_ninoEvent39Slot0Spawn)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent36Steps, sizeof(g_ninoEvent36Steps)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39Slot0Spawn, sizeof(g_ninoEvent39Slot0Spawn)},
    {0},
};
