#include "angles.h"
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
#include "player_struct.h"
#include "nino_ruins_event_15_steps.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_state_words.h"
#include "main_video_task.h"

/* 0x800F6970 */
void NinoRuinsEvent15_PlayPlayerAnimation80(EventScene *scene)
{
    switch (scene->cueTime) {
        case 0:
            RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 0, 0);
            break;
        case 35:
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F6B04 */
void NinoRuinsEvent15_PlayLastKlaymoorAnimation(EventScene *scene)
{
    EntityHeader *actor = scene->entitiesData.headers[0];
    switch (scene->cueTime) {
        case 230:
            actor->step = 7;
            break;
        case 300:
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F68BC */
void NinoRuinsEvent15_PlacePlayerAndShake(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(0x6fe, POOLS_REMOVE);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0x9800000;
            player->rotation.heading = 2048;
            break;
        case 15:
            StartCameraShake(CAMERA_SHAKE_FORCE, 1536, 128);
            StartVibration(0x601, 0x410c0);
            break;
        case 35:
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F69E0 */
void NinoRuinsEvent15_PlacePlayerAndAnimateKlaymoor(EventScene *scene)
{
    Player *player = &g_player;
    EntityHeader *actor;
    actor = scene->entitiesData.headers[0];
    switch (scene->cueTime) {
        case 0:
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.z.value = 0xfc800000;
            player->rotation.heading = 0;
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            actor->step = 1;
            break;
        case 135:
            actor->step = 2;
            break;
        case 248:
            actor->step = 3;
            break;
        case 315:
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F683C */
void NinoRuinsEvent15_StartVoice(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            PlayVoiceClip(2);
            scene->cuePhase++;
            break;
        case 1:
            if (IsCurrentStreamPlaying() != 0) {
                scene->cuePhase = 0;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F6A90 */
void NinoRuinsEvent15_AnimateKlaymoor(EventScene *scene)
{
    EntityHeader *actor = scene->entitiesData.headers[0];
    switch (scene->cueTime) {
        case 260:
            actor->step = 4;
            break;
        case 420:
            actor->step = 6;
            break;
        case 450:
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F65A4 */
void NinoRuinsEvent15_StartTimeline(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t *track;
    uint8_t flags;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_ninoRuinsEvent15CameraScript, g_ninoRuinsEvent15Timeline);
            ResetSceneViewState();
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                track = (uint8_t *)&scene->playerFace;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                InitializeDualMotionTrack(track, g_ninoRuinsEvent15PlayerEyeAnimations,
                                          g_ninoRuinsEvent15PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                AdvanceEventSceneTimeline();
                flags = scene->flags;
                EVENT_START_STEP(scene, 1);
                scene->flags = flags | EVENT_SKIP_LOCKED;
            }
    }
}

/* 0x800F6738 */
void NinoRuinsEvent15_PlacePlayerAndFinish(EventScene *scene)
{
    int musicState;
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            musicState = IsCurrentStreamPlaying();
            if (musicState != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            musicState = IsCurrentStreamStopped();
            if (musicState != 0 && g_screenFadeDirection == 0) {
                if (scene->flags & EVENT_SKIPPED) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                }
                ControlEntityPools(0x6fe, POOLS_REMOVE);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                {
                    uint8_t flags = player->flags;
                    FIObjectPlaced(&g_player); /* frame interpolation */
                    player->position.components.x.value = 0;
                    player->position.components.y.value = 0;
                    player->position.components.z.value = 0x03000000;
                    player->rotation.heading = 0;
                    player->flags = flags | ENTITY_VISIBLE;
                }
                FinishEventScene();
            }
    }
}

/* JP 0x800FA66C; US 0x800FA690 */
EventStep g_ninoRuinsEvent15Timeline[7] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, NinoRuinsEvent15_StartVoice),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, NinoRuinsEvent15_PlacePlayerAndShake),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, NinoRuinsEvent15_PlayPlayerAnimation80),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, NinoRuinsEvent15_PlacePlayerAndAnimateKlaymoor),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, NinoRuinsEvent15_AnimateKlaymoor),
    EVENT_STEP(0, 5, EVENT_UNTIL_TOLD, NinoRuinsEvent15_PlayLastKlaymoorAnimation),
    EVENT_END,
};
