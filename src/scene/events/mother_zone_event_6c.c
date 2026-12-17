#include "frame_counter.h"
#include "area_transition.h"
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
#include "long_vector_views.h"
#include "main_disc.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "event_scene_views.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "scene_outer_callbacks.h"
#include "stage_shared_values.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video_task.h"

/* 0x800F8488 */
void MotherZoneEvent6C_FixRandomSeedAndStart(EventScene *scene)
{
    Player *player = &g_player;
    void *track;
    int result;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            scene->actorTimeData.actor.speaker = 0;
            scene->phase++;
            g_stageSharedValues.savedRandomSeed = NEXT_RANDOM2();
            g_randomSeed = 0x873CA9E4;
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
        case 1:
            result = TryStartPlayerEvent();
            if (result == 0) {
                track = &scene->playerFace;
                PLAYER_DATA(player)->scene.rotationOffset[0] = result;
                PLAYER_DATA(player)->scene.rotationOffset[1] = result;
                InitializeDualMotionTrack(track, g_motherZoneEvent6CPlayerEyeAnimations,
                                          g_motherZoneEvent6CPlayerMouthAnimations);
                HoldPlayerEyes(track, 20);
                HoldPlayerMouth(track, 20);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(2);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(2);
                scene->phase++;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                BeginEventSceneTimeline(g_motherZoneEvent6CCameraScript, g_motherZoneEvent6CTimeline);
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800F889C */
void MotherZoneEvent6C_PlacePlayerAndSpawnSera(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->phase == 0) {
        ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = 0;
        player->position.components.y.value = 0;
        player->position.components.z.value = 0x200000;
        player->rotation.heading = 0;
        RequestPlayerAnimation(0x90, 0, PLAYER_ANIMATION_RESTART);
        SpawnEventEntity(g_motherZoneEvent6CSera);
        scene->phase = 1;
    }
    if (scene->cueTime == 1000) {
        scene->phase = 0;
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800F86B8 */
void MotherZoneEvent6C_RestoreRandomSeedAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            if ((scene->flags & EVENT_SKIPPED) == 0) {
                StartScreenFade(FADE_OUT_TO_WHITE, 0);
                SetGameFlag(FLAG_MOTHER_ZONE_SCENE_75_REQUESTED);
            }
            scene->phase = 1;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                scene->phase++;
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x5c;
                transition->area = 0;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = -128;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                if (IsGameFlagSet(FLAG_MOTHER_ZONE_SCENE_75_REQUESTED)) {
                    transition->fadeOut = 0xff;
                } else {
                    transition->fadeOut = 2;
                }
                return;
            }
            break;
        case 3:
            if (g_areaTransition.state == 0) {
                g_randomSeed = NEXT_RANDOM_SEED2(g_stageSharedValues.savedRandomSeed);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                RestoreSceneControlLock();
                ReleasePlayerFromEvent();
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
                scene->phase++;
            }
    }
}

/* 0x800F843C */
void PlayMotherZoneEvent6C(EventScene *scene)
{
    g_motherZoneEvent6CSteps[scene->step](scene);
    MotherZoneEvent6C_BuildUpQuake(scene);
}

/* 0x800F8A14 */
void MotherZoneEvent6C_BuildUpQuake(EventScene *scene)
{
    short quakeTime;
    uint32_t shade;
    uint32_t strength;
    if (scene->actorTimeData.data.motherZone6C.quakeTime != 0) {
        quakeTime = ++scene->actorTimeData.data.motherZone6C.quakeTime;
        if (quakeTime > 127)
            strength = 127;
        else
            strength = quakeTime;
        if ((g_frameCounter & 1) != 0) {
            StartCameraShake(CAMERA_SHAKE_FORCE, (uint8_t)((uint8_t)strength << 1) + 768, 0);
        }
        StartVibration(0, (uint8_t)(strength + 0x50) | (uint8_t)(strength << 1) << 8 | 0x10000);
        strength <<= 1;
        strength *= 0xff;
        shade = strength >> 8;
        EmitTexturedScreenPrimitive(shade | ((shade & 0xff) << 8) | ((shade & 0xff) << 16) | 0x22000000);
    }
}

/* 0x800F8938 */
void MotherZoneEvent6C_FlashAndQuake(EventScene *scene)
{
    uint32_t brightness;
    uint32_t shade;
    switch (scene->cueTime) {
        /* Any number below 245 compiles the same here. */
        case 0:
            break;
        case 245:
            scene->cuePhase = 8;
            break;
        case 250:
            StartCameraShake(CAMERA_SHAKE_FORCE, 768, 0);
            break;
        case 270:
            scene->actorTimeData.data.motherZone6C.quakeTime = 1;
            break;
    }
    if (scene->cuePhase != 0) {
        brightness = --scene->cuePhase << 5;
        brightness *= 0xff;
        brightness >>= 8;
        shade = brightness & 0xff;
        EmitTexturedScreenPrimitive(brightness | (shade << 8) | (shade << 16) | 0x22000000);
    }
    if (scene->cueTime == 400) {
        scene->phase = 0;
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}
