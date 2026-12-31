#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "player.h"
#include "scene_event_steps.h"
#include "scene_script.h"
#include "state_tables.h"

void NinoEvent32_StartAndHidePlayer(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void NinoEvent32_ChangeAreaAndFinish(EventScene *scene);

/* 0x80101B78 in DAT/ST1902T.BIN */
EventSceneStepFunc g_ninoEvent32Steps[] = {
    NinoEvent32_StartAndHidePlayer,
    RunEventTimelineDimOnSkip,
    NinoEvent32_ChangeAreaAndFinish,
};

/* clang-format off */
/* 0x801019A8 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EntitySpawn g_ninoEvent32Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x1B, 0, 1, 0, { 0, 0, 0, 0 }, 4224, -3840, 0, 1024 },
};
/* clang-format on */

/* clang-format off */
/* 0x801019BC in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EntitySpawn g_ninoEvent32Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x1B, 0, 0, 0, { 0, 0, 0, 0 }, 4480, -3712, 0, 1024 },
};
/* clang-format on */

/* clang-format off */
/* 0x801019D0 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EntitySpawn g_ninoEvent32Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x1B, 0, 0, 0, { 0, 0, 0, 0 }, 4864, -3840, 0, 1024 },
};
/* clang-format on */

/* 0x801019E4 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EntitySpawn g_ninoEvent32Slot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x2D, 0, 0, 0, { 0, 0, 0, 0 }, -48, 0, -32, 0 },
};

/* 0x801019F8 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EntitySpawn g_ninoEvent32Slot5Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x2D, 0, 1, 0, { 0, 0, 0, 0 }, 48, 0, -32, 0 },
};

/* 0x80101A0C in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EntitySpawn g_ninoEvent32Slot6Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x02, 0x2D, 0, 2, 0, { 0, 0, 0, 0 }, 56, -48, 80, 0 },
};

/* 0x80101A20 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EntitySpawn g_ninoEvent32Slot7Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_ACTOR, 0x02, 0x2D, 0, 3, 0, { 0, 0, 0, 0 }, -56, -48, 80, 0 },
};

/* 0x80101A34 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
EntitySpawn g_ninoEvent32Slot8Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_ACTOR, 0x02, 0x2D, 0, 4, 0, { 0, 0, 0, 0 }, 0, -72, 144, 0 },
};

/* 0x80101A48 in DAT/ST1902T.BIN and DAT/ST19T.BIN */
SceneWord g_ninoEvent32CameraScript[66] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_AT(642, -3754, -2080),
    SCENE_CAMERA_ANGLE(-154, 112, 704),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 60, 452, -4346, -5904),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 60, 102, 112, 704),

    SCENE_AT_CUE(1, 0),
    SCENE_SPAWN(g_ninoEvent32Slot1Spawn),
    SCENE_SPAWN(g_ninoEvent32Slot2Spawn),
    SCENE_SPAWN(g_ninoEvent32Slot3Spawn),

    SCENE_AT_CUE(2, 0),
    SCENE_REMOVE(g_ninoEvent32Slot2Spawn),
    SCENE_REMOVE(g_ninoEvent32Slot3Spawn),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(1, 208, -64, -194),
    SCENE_CAMERA_ANGLE(3254, 96, 704),

    SCENE_AT_CUE(3, 0),
    SCENE_SPAWN(g_ninoEvent32Slot4Spawn),
    SCENE_SPAWN(g_ninoEvent32Slot5Spawn),
    SCENE_SPAWN(g_ninoEvent32Slot6Spawn),
    SCENE_SPAWN(g_ninoEvent32Slot7Spawn),
    SCENE_SPAWN(g_ninoEvent32Slot8Spawn),
    SCENE_FOCUS_AT(0, -64, 168),
    SCENE_CAMERA_ANGLE(0, 182, 560),
    SCENE_END,
};
