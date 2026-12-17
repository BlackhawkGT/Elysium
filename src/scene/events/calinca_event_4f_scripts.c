#include "entity_spawn.h"
#include "player.h"
#include "scene_script.h"
#include "scene_data.h"
#include "game_functions.h"
#include "scene_functions.h"
#include "message_ids.h"
#include "calinca_city_scene_entities.h"

/* Roll and Maria's daughter. The camera script spawns Roll and the scene spawns the daughter; at its end, the scene
   swaps both for the last two records. */
/* clang-format off */
/* 0x800F4BD4 */
EntitySpawn g_calincaEvent4FEntities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 3, 16, 0, { 0, 0, 0, 0 }, 304, -16, 64, 800 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 3, 22, 0, { 1, 0, 0, 0 }, 288, -16, 64, 1264 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 16, 0, { 0, 128, 0, MESSAGE_YOSYONKE_A_GO_TO_RUINS_SOON }, -240, 0, 128, 3360 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 22, 0, { 0, 128, 0, MESSAGE_YOSYONKE_A_DAD_ALREADY_TOLD_YOU }, 336, -256, -256, 2112 },
};
/* clang-format on */

/* 0x800F4C24 */
/* There is no SCENE_END here; the script runs on into the next table, whose first word stops it as SCENE_END would. */
SceneWord g_calincaEvent4FCameraScript[61] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-220, -600, -634),
    SCENE_CAMERA_ANGLE(356, 240, 0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_SPAWN(&g_calincaEvent4FEntities[0]),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-417, -32, 415),
    SCENE_CAMERA_ANGLE(1721, 3840, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-45, -432, 189),
    SCENE_CAMERA_ANGLE(1264, 112, 0),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(456, -528, -148),
    SCENE_CAMERA_ANGLE(3504, 360, 0),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(-45, -144, -71),
    SCENE_CAMERA_ANGLE(3636, 10, 0),
    TIMELINE_STEP_WORD(0, 0, EVENT_UNTIL_TOLD), /* g_calincaEvent4FTimeline follows on the PS1 */
};

/* 0x800F4D14 */
EventStep g_calincaEvent4FTimeline[6] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, CalincaEvent4F_LookAround),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, CalincaEvent4F_WalkInAndMeetChild),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, CalincaEvent4F_HearFatherWentToRuins),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, CalincaEvent4F_AskChildAboutJoe),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, CalincaEvent4F_RollReactsAndFinish),
    EVENT_END,
};
