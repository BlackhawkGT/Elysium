#include "entity_spawn.h"
#include "event_timeline.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "player.h"
#include "scene_event_steps.h"
#include "scene_functions.h"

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

extern EntitySpawn g_ninoEvent3DStageEntities[];

/* Entities the camera script spawns. */
/* clang-format off */
/* 0x801080F8 in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
EntitySpawn g_ninoEvent3DSlot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x21, 0, 1, 0, { 0, 0, 0, 0 }, 256, -2368, -4608, 2048 },
};
/* clang-format on */

/* 0x801081C0 in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
SceneWord g_ninoEvent3DCameraScript[37] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(g_ninoEvent3DSlot0Spawn),
    SCENE_SPAWN(g_ninoEvent3DStageEntities),
    SCENE_SPAWN(&g_ninoEvent3DStageEntities[1]),
    SCENE_SPAWN(&g_ninoEvent3DStageEntities[2]),
    SCENE_SPAWN(&g_ninoEvent3DStageEntities[3]),
    SCENE_FOCUS_AT(-62, -2560, -5372),
    SCENE_CAMERA_ANGLE(134, 112, 896),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(28, -2272, -2388),
    SCENE_CAMERA_ANGLE(1686, 112, 896),
    SCENE_END,
};

/* 0x80108254 in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
EventStep g_ninoEvent3DTimeline[3] = {
    EVENT_STEP(0, 0, 180, StartPlayerStandAnimation),
    EVENT_STEP(0, 1, 120, DoNothing),
    EVENT_END,
};
