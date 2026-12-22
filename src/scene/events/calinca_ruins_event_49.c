#include "angles.h"
#include "area_transition.h"
#include "calinca_ruins_scene_tables.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_status.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_video_task.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "runtime_startup.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x80100C54 */
void CalincaRuinsEvent49_FinishAndChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            scene->phase++;
            break;
        case 1:
            if (g_screenFadeDirection != 0) {
                return;
            }
            scene->phase++;
            break;
        case 2:
            if ((scene->flags & EVENT_SKIPPED) != 0) {
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            }
            ControlEntityPools(0xefe, POOLS_REMOVE);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x2f;
            transition->area = 6;
            transition->posX = -6442;
            transition->posY = -256;
            transition->posZ = 5990;
            transition->angle = 2048;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            FinishEventScene();
            break;
    }
}

/* 0x80100D74 */
void CalincaRuinsEvent49_PlacePlayerAndSkateIn(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(-6720);
            player->position.components.y.value = WORLD_UNITS(-256);
            player->position.components.z.value = WORLD_UNITS(5990);
            player->rotation.heading = 3072;
            player->velocity.x = 0;
            player->velocity.y = 0;
            player->velocity.z = 0;
            player->airborne = 0;
            player->wasAirborne = 0;
            break;
        case 30:
            scene->cuePhase++;
            scene->actorTimeData.data.calincaRuins49.playerX = player->position.components.x.parts.units;
            scene->actorTimeData.data.calincaRuins49.playerY = player->position.components.y.parts.units;
            scene->actorTimeData.data.calincaRuins49.playerZ = player->position.components.z.parts.units;
            g_eventController.held = 0;
            g_eventController.pressed = 0;
            break;
    }
    if (scene->cuePhase == 0) {
        g_eventController.held = (uint16_t)player->forwardButton | (uint16_t)player->skateButton;
    }
}

/* 0x80100E5C */
void CalincaRuinsEvent49_CueHangekals(EventScene *scene)
{
    switch (scene->cueTime) {
        case 0:
            scene->entitiesData.actors[0]->spawn.settings.spawnSetting = 1;
            return;
        case 10:
            scene->entitiesData.actors[1]->spawn.settings.spawnSetting = 1;
            return;
        case 30:
            scene->entitiesData.actors[0]->spawn.settings.spawnSetting = 2;
            return;
        case 33:
            scene->entitiesData.actors[1]->spawn.settings.spawnSetting = 2;
            return;
        case 35:
            scene->entitiesData.actors[2]->spawn.settings.spawnSetting = 2;
    }
}

/* 0x80100B34 */
void CalincaRuinsEvent49_StartAndSpawnHangekals(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            scene->phase = 1;
        case 1:
            BeginEventSceneTimeline(g_calincaRuinsEvent49CameraScript, g_calincaRuinsEvent49Timeline);
            AdvanceEventSceneTimeline();
            scene->step = 1;
            scene->phase = 0;
            SpawnEventEntity(&g_calincaRuinsEvent49Entities.firstHangekal);
            SpawnEventEntity(&g_calincaRuinsEvent49Entities.secondHangekal);
            SpawnEventEntity(&g_calincaRuinsEvent49Entities.thirdHangekal);
    }
}

/* 0x80100D6C */
void CalincaRuinsEvent49_DoNothing(void *unused)
{
}

/* 0x80100E54 */
void CalincaRuinsEvent49_DoNothing2(void *unused)
{
}

/* clang-format off */
/* 0x80104084 */
SceneWord g_calincaRuinsEvent49CameraScript[29] = {
    SCENE_AT_FRAME(0),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(-6859, -400, 5987),
    SCENE_CAMERA_ANGLE(3040, 16, 512),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(-6654, -544, 6070),
    SCENE_CAMERA_ANGLE(1264, 80, 656),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-4100, -575, 5222),
    SCENE_CAMERA_ANGLE(1024, 32, 704),
    SCENE_END,
};
/* clang-format on */

/* JP 0x801040F8; US 0x8010411C */
EventStep g_calincaRuinsEvent49Timeline[5] = {
    EVENT_STEP(0, 0, 30, CalincaRuinsEvent49_DoNothing),
    EVENT_STEP(0, 1, 45, CalincaRuinsEvent49_PlacePlayerAndSkateIn),
    EVENT_STEP(0, 2, 45, CalincaRuinsEvent49_DoNothing2),
    EVENT_STEP(0, 3, 150, CalincaRuinsEvent49_CueHangekals),
    EVENT_END,
};
