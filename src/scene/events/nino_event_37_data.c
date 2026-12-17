#include "entity_spawn.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "player.h"
#include "scene_event_steps.h"

void NinoEvent37_HidePlayerAndSetTransition(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void NinoEvent37_ChangeAreaAndFinish(EventScene *scene);

/* 0x8010813C in DAT/ST1802T.BIN */
EventSceneStepFunc g_ninoEvent37Steps[3] = {
    NinoEvent37_HidePlayerAndSetTransition,
    RunEventTimelineDimOnSkip,
    NinoEvent37_ChangeAreaAndFinish,
};

/* 0x80108148 in DAT/ST1802T.BIN */
EntitySpawn g_ninoEvent38Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x04, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 0, -14336, 8192, 0 },
};

/* 0x80107EE0 */
EntitySpawn g_ninoEvent37Spawns[13] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x04, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 0, -14336, 8192, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, 0x0A, 0x1B, 2, 0, 0, { 0, 0, 0, 0 }, 0, -5760, 0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x2D, 2, 0, 0, { 0, 0, 0, 0 }, -48, 0, -32, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x2D, 2, 1, 0, { 0, 0, 0, 0 }, 48, 0, -32, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x2D, 2, 2, 0, { 0, 0, 0, 0 }, 56, -48, 80, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x2D, 2, 3, 0, { 0, 0, 0, 0 }, -56, -48, 80, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x02, 0x2D, 2, 4, 0, { 0, 0, 0, 0 }, 0, -72, 144, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_MODEL, 0x0A, 0x1B, 2, 1, 0, { 0, 0, 0, 0 }, 0, -5760, 0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_ACTOR, 0x02, 0x2D, 2, 5, 0, { 0, 0, 0, 0 }, 128, -2688, -384, 768 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 9, SPAWN_ACTOR, 0x02, 0x2D, 2, 5, 0, { 0, 0, 0, 0 }, -384, -2688, -128, 2304 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 10, SPAWN_ACTOR, 0x02, 0x2D, 2, 5, 0, { 0, 0, 0, 0 }, 512, -2688, 256, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 11, SPAWN_MODEL, 0x0A, 0x2D, 1, 0, 0, { 0, 0, 0, 0 }, 0, -2656, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 12, SPAWN_MODEL, 0x0A, 0x1B, 1, 1, 0, { 43, 0, 0, 0 }, 0, -3328, -3584, 2048 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_37_data[] = {
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent37Spawns, sizeof(g_ninoEvent37Spawns)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent37Steps, sizeof(g_ninoEvent37Steps)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent38Slot0Spawn, sizeof(g_ninoEvent38Slot0Spawn)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent37Spawns, sizeof(g_ninoEvent37Spawns)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent37Steps, sizeof(g_ninoEvent37Steps)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent38Slot0Spawn, sizeof(g_ninoEvent38Slot0Spawn)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent37Spawns, sizeof(g_ninoEvent37Spawns)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent37Steps, sizeof(g_ninoEvent37Steps)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent38Slot0Spawn, sizeof(g_ninoEvent38Slot0Spawn)},
    {0},
};
