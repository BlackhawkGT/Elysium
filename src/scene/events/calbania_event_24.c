#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "item_ids.h"
#include "items.h"
#include "long_vector_views.h"
#include "main_disc.h"
#include "main_video_task.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "staff_roll.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F91AC */
void CalbaniaEvent24_SignalBirdbot(EventScene *scene)
{
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(0xefe, POOLS_REMOVE);
            break;
        case 10:
            scene->entitiesData.headers[1]->spawn.settings.spawnSetting = 1;
            return;
    }
}

/* 0x800F9204 */
void CalbaniaEvent24_PlacePlayerAndSignalShu(EventScene *scene)
{
    Player *player = &g_player;
    SmallEntity *smallEntity;
    switch (scene->cueTime) {
        case 0:
            scene->cuePhase = 0;
            ControlEntityPools(0xefe, POOLS_REMOVE);
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xfe700000;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0;
            player->rotation.heading = ANGLE_270;
            RequestPlayerAnimation(0x8a, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 24:
            smallEntity = CreateSmallEntity();
            if (smallEntity != 0) {
                smallEntity->flags = ENTITY_ACTIVE;
                smallEntity->type = 0x2a;
                return;
            }
            break;
        case 30:
            scene->entitiesData.headers[2]->spawn.settings.spawnSetting = 1;
            RequestPlayerAnimation(0x8b, 0, PLAYER_ANIMATION_RESTART);
            SetMouthAnimation(&scene->playerFace, 5, 0);
            return;
    }
}

/* 0x800F8DB4 */
void CalbaniaEvent24_ChangeStageAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    int streamStatus;
    switch (scene->phase) {
        case 0:
            streamStatus = IsCurrentStreamPlaying();
            if (streamStatus != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            return;
        case 1:
            streamStatus = IsCurrentStreamStopped();
            if (streamStatus != 0 && g_screenFadeDirection == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            scene->phase++;
            transition->state = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x30;
            transition->area = 2;
            transition->posX = 480;
            transition->posY = 0;
            transition->posZ = 2688;
            transition->angle = ANGLE_90;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            StartScreenFade(FADE_OUT_TO_BLACK_AT_ONCE, 0);
            return;
        case 3:
            if (g_screenFadeDirection == 0 && transition->state == 0) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                ControlEntityPools(0x6fe, POOLS_REMOVE);
                FinishEventScene();
            }
    }
}

/* 0x800F8F14 */
void CalbaniaEvent24_PlayerTalksWithShu(EventScene *scene)
{
    Player *player = &g_player; /* Dead code - set but never used. */
    switch (scene->cueTime) {
        case 15:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 1;
            break;
        case 90:
            RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 115:
            RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
            SetMouthAnimation(&scene->playerFace, 2, 0);
            break;
        case 165:
            SetMouthAnimation(&scene->playerFace, 0, 0);
            break;
        case 185:
            RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 2, 0);
            SetMouthAnimation(&scene->playerFace, 3, 0);
            break;
        case 210:
            SetMouthAnimation(&scene->playerFace, 0, 0);
            break;
        case 215:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 2;
            break;
        case 225:
            scene->cuePhase = 1;
            g_player.animationStatus = 0;
            RequestPlayerAnimation(0x87, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 233:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 3;
            break;
        case 251:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 4;
            break;
        case 259:
            scene->cuePhase = 3;
            g_player.animationStatus = 0;
            RequestPlayerAnimation(0x89, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 3, 0);
            SetMouthAnimation(&scene->playerFace, 4, 0);
            break;
        case 263:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 5;
    }
    switch (scene->cuePhase) {
        case 0:
            break;
        case 1:
            if ((signed char)g_player.animationStatus < 0) {
                scene->cuePhase++;
                g_player.rotation.heading ^= ANGLE_180;
                RequestPlayerAnimation(0x88, 0, PLAYER_ANIMATION_RESTART);
                MoveEntityLocal((EntityBody *)&g_player, 0, 0, -496);
            }
            break;
        case 2:
            MoveEntityLocal((EntityBody *)&g_player, 0, 0, -80);
            break;
    }
}

/* 0x800F9308 */
void CalbaniaEvent24_TurnAroundAndLeaveWithShu(EventScene *scene)
{
    Player *player;
    switch (scene->cueTime) {
        case 0:
            scene->cuePhase = 0;
            scene->entitiesData.headers[2]->spawn.settings.spawnSetting = 2;
            scene->entitiesData.bodies[2]->rotation.heading = ANGLE_90;
            player = &g_player;
            player->rotation.heading ^= ANGLE_180;
            player->animationStatus = 0;
            break;
        case 15:
            scene->cuePhase = 1;
            scene->entitiesData.headers[2]->spawn.settings.spawnSetting = 3;
            break;
    }
    switch (scene->cuePhase) {
        case 0:
            break;
        case 1:
            scene->cuePhase++;
            RequestPlayerAnimation(8, 0, PLAYER_ANIMATION_RESTART);
            return;
        case 2:
            if (*(signed char *)&g_playerAnimationStatus < 0) {
                scene->cuePhase++;
                RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
            }
        case 3:
            MoveEntityLocal((struct EntityBody *)&g_player, 0, 0, -304);
            return;
    }
}

/* 0x800F8BAC */
void CalbaniaEvent24_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t sceneFlags;
    unsigned result;
    FaceMotion *track;
    switch (scene->phase) {
        case 0:
            scene->phase = 1;
            scene->flags |= EVENT_SKIP_LOCKED;
        case 1:
            scene->phase++;
            ControlEntityPools(0xefe, POOLS_REMOVE);
            ResetSceneViewState();
            BeginEventSceneTimeline(g_calbaniaEvent24CameraScript, g_calbaniaEvent24Timeline);
            AdvanceEventSceneTimeline();
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(-316);
            player->position.components.y.value = 0;
            player->position.components.z.value = 0;
            player->rotation.heading = 3072;
        case 2:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                scene->phase++;
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_calbaniaEvent24PlayerEyeAnimations,
                                          g_calbaniaEvent24PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
                return;
            }
            break;
        case 3:
            PlayVoiceClip(0xc);
            scene->phase++;
            return;
        case 4:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                sceneFlags = scene->flags;
                scene->flags = sceneFlags & ~EVENT_SKIP_LOCKED;
                EVENT_START_STEP(scene, 1);
            }
    }
}
