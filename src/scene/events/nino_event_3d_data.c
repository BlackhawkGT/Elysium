#include "game_functions.h"
#include "handler_tables.h"
#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"

void NinoEvent3D_StartAndHidePlayer(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void NinoEvent3D_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x8010826C in DAT/ST1703T.BIN */
EventSceneStepFunc g_ninoEvent3DSteps[3] = {
    NinoEvent3D_StartAndHidePlayer,
    RunEventTimelineDimOnSkip,
    NinoEvent3D_RespawnEntitiesAndFinish,
};

/* JP 0x80108278; US 0x8010829C in DAT/ST1703T.BIN */
EntitySpawn g_ninoEvent3ESlot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, SPAWN_LATE_UPDATE, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 0, -14336, 8192, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_3d_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent3DSteps, sizeof(g_ninoEvent3DSteps)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent3ESlot0Spawn, sizeof(g_ninoEvent3ESlot0Spawn)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent3DSteps, sizeof(g_ninoEvent3DSteps)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent3ESlot0Spawn, sizeof(g_ninoEvent3ESlot0Spawn)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent3DSteps, sizeof(g_ninoEvent3DSteps)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent3ESlot0Spawn, sizeof(g_ninoEvent3ESlot0Spawn)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent3DSteps, sizeof(g_ninoEvent3DSteps)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent3ESlot0Spawn, sizeof(g_ninoEvent3ESlot0Spawn)},
    {0},
};
