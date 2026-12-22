#include "entity.h"
#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "scene_script.h"
#include "state_tables.h"

extern EntitySpawn g_saulKadaRuinsEvent42Entities[];

/* The first three entities the camera script spawns */
/* 0x8010740C */
EntitySpawn g_saulKadaRuinsEvent42Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x51, 1, 0, 0, { 0, 0, 0, 0 }, 1024, -192, 512, 1024 }, /* Hover Gustaff */
};

/* 0x80107420 */
EntitySpawn g_saulKadaRuinsEvent42Slot1Spawn[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x00, 0x0B, 2, 0, 0, { 0, 0, 0, 0 }, 768, 16, 352, 1024 }, /* Servbot */
};

/* 0x80107434 */
EntitySpawn g_saulKadaRuinsEvent42Slot2Spawn[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x00, 0x0B, 2, 0, 0, { 1, 0, 0, 0 }, 768, 16, 672, 1024 }, /* Servbot */
};

/* 0x80107484 */
SceneWord g_saulKadaRuinsEvent42CameraScript[78] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(-920, -160, 462),
    SCENE_CAMERA_ANGLE(3232, 144, 704),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(-946, -144, 512),
    SCENE_CAMERA_ANGLE(1024, 112, 704),
    SCENE_SPAWN(g_saulKadaRuinsEvent42Slot0Spawn),
    SCENE_SPAWN(g_saulKadaRuinsEvent42Slot1Spawn),
    SCENE_SPAWN(g_saulKadaRuinsEvent42Slot2Spawn),
    SCENE_SPAWN(g_saulKadaRuinsEvent42Entities),
    SCENE_SPAWN(&g_saulKadaRuinsEvent42Entities[1]),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(-179, -48, 572),
    SCENE_CAMERA_ANGLE(544, 0, 672),

    SCENE_AT_CUE(2, 30),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 70, -179, -208, 572),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-1331, -128, 749),
    SCENE_CAMERA_ANGLE(3440, 4048, 672),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(-167, -144, 421),
    SCENE_CAMERA_ANGLE(1552, 4000, 672),

    SCENE_AT_CUE(5, 0),
    SCENE_FOCUS_AT(-299, -144, 497),
    SCENE_CAMERA_ANGLE(1024, 80, 672),
    SCENE_END,
};

void SaulKadaRuinsEvent42_StartAndPlacePlayer(EventScene *scene);
void SaulKadaRuinsEvent40_RunSkippableTimeline(EventScene *scene);
void SaulKadaRuinsEvent42_SpawnHoverGustaffAndFinish(EventScene *scene);

/* 0x80107638 */
EventSceneStepFunc g_saulKadaRuinsEvent42Steps[] = {
    SaulKadaRuinsEvent42_StartAndPlacePlayer,
    SaulKadaRuinsEvent40_RunSkippableTimeline,
    SaulKadaRuinsEvent42_SpawnHoverGustaffAndFinish,
};
