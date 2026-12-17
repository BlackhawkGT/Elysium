#include "game_functions.h"
#include "handler_tables.h"
#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"

void NinoEvent38_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void NinoEvent38_ChangeAreaAndFinish(EventScene *scene);

/* 0x801081D4 in DAT/ST1802T.BIN */
EventSceneStepFunc g_ninoEvent38Steps[3] = {
    NinoEvent38_StartAndPlayVoice,
    RunEventTimelineDimOnSkip,
    NinoEvent38_ChangeAreaAndFinish,
};

/* 0x801081E0 in DAT/ST1802T.BIN */
EntitySpawn g_ninoEvent3ASlot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x04, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 0, -14336, 8192, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_38_data[] = {
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent38Steps, sizeof(g_ninoEvent38Steps)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3ASlot0Spawn, sizeof(g_ninoEvent3ASlot0Spawn)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent38Steps, sizeof(g_ninoEvent38Steps)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3ASlot0Spawn, sizeof(g_ninoEvent3ASlot0Spawn)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent38Steps, sizeof(g_ninoEvent38Steps)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3ASlot0Spawn, sizeof(g_ninoEvent3ASlot0Spawn)},
    {0},
};
