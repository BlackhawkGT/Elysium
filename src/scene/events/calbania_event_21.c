#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "calbania_event_21.h"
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
#include "game_player_animation.h"
#include "game_player_status.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800FFA28 */
void CalbaniaEvent21_PosePlayerAndBlink(EventScene *scene)
{
    switch (scene->cueTime) {
        case 0:
            RequestPlayerAnimation(0x81, 16, PLAYER_ANIMATION_RESTART);
            break;
        case 15:
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 1, 0);
            SetMouthAnimation(&scene->playerFace, 1, 0);
            return;
    }
}

/* 0x800FF904 */
void CalbaniaEvent21_WalkShuToHerSpot(EventScene *scene)
{
    if (scene->cueTime == 60) {
        scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 1;
    }
    if ((scene->entitiesData.bodies[0] != 0 ? scene->entitiesData.bodies[0]->position.components.z.parts.units : 0) == 160) {
        AdvanceEventSceneCue(1);
    }
}

/* 0x800FF598 */
void CalbaniaEvent21_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t flags;
    int result;
    FaceMotion *track;
    switch (scene->phase) {
        case 0:
            scene->phase = 1;
            scene->flags |= EVENT_SKIP_LOCKED;
            ControlEntityPools(0xefe, POOLS_REMOVE);
            ResetSceneViewState();
            BeginEventSceneTimeline(g_calbaniaEvent21Commands, g_calbaniaEvent21Timeline);
            AdvanceEventSceneTimeline();
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0x3200000;
            player->position.components.y.value = 0xffff0000;
            player->position.components.z.value = 0xb600000;
            player->rotation.heading = 0;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                scene->phase++;
                RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_calbaniaEvent21PlayerEyeAnimations,
                                          g_calbaniaEvent21PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                return;
            }
            break;
        case 2:
            PlaySoundAlways(MUSIC_GLYDES_BASE_4);
            PlayVoiceClip(9);
            scene->phase++;
            return;
        case 3:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                flags = scene->flags;
                EVENT_START_STEP(scene, 1);
                scene->flags = flags & ~EVENT_SKIP_LOCKED;
            }
    }
}

/* 0x800FF7B8 */
void CalbaniaEvent21_ChangeStageAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    int streamStatus;
    switch (scene->phase) {
        case 0:
            if ((scene->flags & EVENT_SKIPPED) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK_AT_ONCE, 0);
            }
            streamStatus = IsCurrentStreamPlaying();
            if (streamStatus != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            break;
        case 1:
            streamStatus = IsCurrentStreamStopped();
            if (streamStatus != 0 && g_screenFadeDirection == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            ControlEntityPools(0xefe, POOLS_REMOVE);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            transition->state = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x30;
            transition->area = 0;
            transition->posX = 800;
            transition->posY = -1;
            transition->posZ = 2912;
            transition->angle = 0;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0;
            FinishEventScene();
            return;
    }
}

/* 0x800FFAB0 */
void CalbaniaEvent21_StartShuAndBirdbotLastSteps(EventScene *scene)
{
    if (scene->cueTime == 0) {
        scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 4;
        scene->entitiesData.headers[1]->spawn.settings.spawnSetting = 4;
    }
}

/* 0x800FF958 */
void CalbaniaEvent21_ShuTalksThenBirdbotArrives(EventScene *scene)
{
    switch (scene->cueTime) {
        case 25:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 2;
            break;
        case 227:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 3;
            break;
        case 230:
            SpawnEventEntity(g_calbaniaEvent21Entity);
            break;
        case 262:
            scene->entitiesData.headers[1]->spawn.settings.spawnSetting = 1;
            break;
        case 342:
            scene->entitiesData.headers[1]->spawn.settings.spawnSetting = 2;
            break;
        case 372:
            scene->entitiesData.headers[1]->spawn.settings.spawnSetting = 3;
            break;
    }
}

/* 0x80102DC4 */
EventStep g_calbaniaEvent21Timeline[5] = {
    EVENT_STEP(0, 0, 180, CalbaniaEvent21_WalkShuToHerSpot),
    EVENT_STEP(0, 1, 462, CalbaniaEvent21_ShuTalksThenBirdbotArrives),
    EVENT_STEP(0, 2, 80, CalbaniaEvent21_PosePlayerAndBlink),
    EVENT_STEP(0, 3, 150, CalbaniaEvent21_StartShuAndBirdbotLastSteps),
    EVENT_END,
};
