#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "calinca_arrival_scene_steps.h"
#include "player_struct.h"
#include "event_scene_views.h"
#include "scene_script.h"
#include "game_bin_functions.h"
#include "main_state_words.h"
#include "main_video_task.h"

/* 0x800F0BFC */
void CalincaEvent55_ChangeStageAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    int streamState;
    switch (scene->phase) {
        case 0:
            streamState = IsCurrentStreamPlaying();
            if (streamState != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            streamState = IsCurrentStreamStopped();
            if ((streamState != 0) && (g_screenFadeDirection == 0)) {
                RemoveActor(scene->entitiesData.entities[0]);
                ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 4;
                transition->area = 0;
                transition->posX = 0;
                transition->posY = -1;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
                scene->phase++;
            }
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            SetGameFlag(FLAG_AREA_VISITED_BASE);
            RestoreSceneControlLock();
            g_playerFlags |= ENTITY_VISIBLE;
            SetPendingVoiceClipSeek(-1);
            FinishEventScene();
            return;
    }
}

/* 0x800F086C */
void CalincaEvent55_StartEntityDescent(EventScene *scene)
{
    Actor *entity;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            g_player.flags &= ~ENTITY_VISIBLE;
            entity = g_stageEntities.actor;
            scene->entitiesData.entities[0] = g_stageEntities.bytes;
            scene->actorTimeData.data.calinca55.landingY = entity->position.components.y.parts.units;
            entity->position.components.y.parts.units -= 1024;
            entity->velocity.y = 256;
            entity->acceleration.y = -16;
            scene->actorTimeData.data.calinca55.landingZ = entity->position.components.z.parts.units;
            entity->position.components.z.parts.units += 128;
            entity->velocity.z = 0;
            entity->acceleration.z = 0;
            entity->spawn.settings.spawnSetting = 1;
            entity->spawn.settings.spawnSetting2 = 0;
            scene->phase++;
        case 1:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0xf);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(0xf);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                BeginEventSceneTimeline(g_calincaEvent55CameraScript, g_calincaEvent55Timeline);
                AdvanceEventSceneTimeline();
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800F09EC */
void CalincaEvent55_LowerEntityToLanding(EventScene *scene)
{
    Actor *entity;
    entity = scene->entitiesData.actors[0];
    switch (scene->phase) {
        case 0:
            if ((entity->phase == 0) &&
                (entity->position.components.y.parts.units >= scene->actorTimeData.data.calinca55.landingY - 512)) {
                entity->spawn.settings.spawnSetting2 = 0x40;
                entity->phase++;
            }
            if (entity->position.components.y.parts.units >= scene->actorTimeData.data.calinca55.landingY - 256) {
                scene->phase++;
            }
            break;
        case 1:
            entity->velocity.y = entity->velocity.y + entity->acceleration.y;
            if (entity->velocity.y <= 32) {
                entity->velocity.y = 32;
                entity->acceleration.y = 0;
                scene->phase++;
            }
            break;
        case 2:
            if (entity->position.components.y.parts.units >= scene->actorTimeData.data.calinca55.landingY) {
                entity->position.components.y.parts.units = scene->actorTimeData.data.calinca55.landingY;
                entity->velocity.y = 0;
                entity->acceleration.y = 0;
                entity->velocity.z = -32;
                scene->phase++;
            }
            break;
        case 3:
            if (entity->position.components.z.parts.units <= scene->actorTimeData.data.calinca55.landingZ) {
                entity->position.components.z.parts.units = scene->actorTimeData.data.calinca55.landingZ;
                entity->velocity.z = 0;
                scene->counter = 0;
                scene->phase++;
            }
            break;
        case 4:
            if (scene->counter == 30) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->phase++;
            } else {
                scene->counter++;
            }
            break;
        case 5:
            if (g_screenFadeDirection == 0) {
                EVENT_START_STEP(scene, 2);
            }
    }
    MoveEntityLocal(entity, 0, entity->velocity.y, entity->velocity.z);
    if ((TrySkipEventScene() != 0) && (g_drawBufferIndex != 0)) {
        StartScreenFade(FADE_DIM_TO_BLACK, 0);
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
}

/* clang-format off */
/* 0x800F4D98 */
SceneWord g_calincaEvent55CameraScript[11] = {
    SCENE_AT_FRAME(0),
    SCENE_CAMERA_PLACED,
    SCENE_FOCUS_ON_ENTITY(0, 160, 0, -640),
    SCENE_CAMERA_AT(512, -1792, -2560),
    SCENE_END,
};
/* clang-format on */

/* JP 0x800F4DC4; US 0x800F5344 */
EventStep g_calincaEvent55Timeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, 0),
    EVENT_END,
};
