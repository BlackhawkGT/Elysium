#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocation_views.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_functions.h"
#include "main_state_words.h"
#include "main_video.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "race_state.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "screen_fade_state.h"
#include "shop_tables.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_shared_values.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_map_views.h"
#include "world_units.h"

/* 0x800F8B50 */
void MotherZoneEvent75_FadeOutMusic(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime == 0)
                break;
            if (scene->cueTime == 240) {
                if (IsCurrentStreamPlaying() != 0) {
                    BeginCurrentStreamFade(8);
                }
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->cuePhase++;
            }
            break;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F8448 */
void MotherZoneEvent75_RestoreRandomSeedAndFinish(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            if ((scene->flags & EVENT_SKIPPED) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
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
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                scene->phase++;
                return;
            }
            break;
        case 3:
            g_randomSeed = NEXT_RANDOM_SEED2(g_stageSharedValues.savedRandomSeed);
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            RestoreSceneControlLock();
            ReleasePlayerFromEvent();
            SetPendingVoiceClipSeek(-1);
            FinishEventScene();
            scene->phase++;
    }
}

/* 0x800F820C */
void MotherZoneEvent75_FixRandomSeedAndStart(EventScene *scene)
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
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                PLAYER_DATA(player)->scene.rotationOffset[0] = result;
                PLAYER_DATA(player)->scene.rotationOffset[1] = result;
                RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_motherZoneEvent75PlayerEyeAnimations,
                                          g_motherZoneEvent75PlayerMouthAnimations);
                SetEyeAnimation(track, 2, 0);
                SetMouthAnimation(track, 0, 0);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(6);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(6);
                scene->phase++;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                StartScreenFade(FADE_IN_FROM_WHITE_SLOW, 0);
                BeginEventSceneTimeline(g_motherZoneEvent75CameraScript, g_motherZoneEvent75Timeline);
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800F89F4 */
void MotherZoneEvent75_PlacePlayerAndQuake(EventScene *scene)
{
    Player *player;
    uint8_t quakeTimer;
    uint32_t brightness;
    uint32_t color;
    uint32_t colorByte;
    if (scene->cuePhase == 0) {
        scene->flags &= ~EVENT_SKIP_LOCKED;
        player = &g_player;
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.parts.units = 0;
        player->position.components.y.parts.units = 0;
        player->position.components.z.parts.units = 52;
        player->rotation.heading = 0;
        RequestPlayerAnimation(0x93, 0, PLAYER_ANIMATION_RESTART);
        scene->actorTimeData.data.motherZone75.quakeTimer = 220;
        scene->cuePhase++;
    }
    if (scene->actorTimeData.data.motherZone75.quakeTimer != 0) {
        quakeTimer = scene->actorTimeData.data.motherZone75.quakeTimer - 1;
        scene->actorTimeData.data.motherZone75.quakeTimer = quakeTimer;
        if (quakeTimer != 0) {
            if ((g_frameCounter & 1) != 0) {
                StartCameraShake(CAMERA_SHAKE_FORCE, 1536, 128);
            }
            StartVibration(0, 0x18c8c);
        } else {
            StartCameraShake(CAMERA_SHAKE_FORCE, 2560, 128);
            StartVibration(0x1001, 0x872ff);
        }
        if (scene->actorTimeData.data.motherZone75.quakeTimer > 15) {
            brightness = 15;
        } else {
            brightness = scene->actorTimeData.data.motherZone75.quakeTimer;
        }
        color = (brightness << 4) * 0xff;
        colorByte = color >> 8;
        EmitTexturedScreenPrimitive((color >> 9) | ((colorByte & 0xfe) << 7) | ((colorByte & 0xff) << 16) | 0x22000000);
    }
    if (scene->cueTime == 370) {
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800F85A4 */
void MotherZoneEvent75_PushPlayerBackWithShaking(EventScene *scene)
{
    Player *player = &g_player;
    short timer;
    Model *model;
    uint32_t brightness;
    uint32_t color;
    uint32_t colorByte;
    uint32_t seed;
    switch (scene->cuePhase) {
        case 0: {
            Player *placed;
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            SpawnEventEntity(g_motherZoneEvent75Entity);
            placed = &g_player;
            placed->position.components.x.parts.units = 0;
            placed->position.components.y.parts.units = 0;
            placed->position.components.z.parts.units = -128;
            RequestPlayerAnimation(0x91, 0, PLAYER_ANIMATION_RESTART);
            StartScreenFade(FADE_IN_FROM_WHITE, 0);
            scene->cuePhase++;
        }
        case 1:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                scene->cuePhase++;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_SEEKING) == 0 && g_screenFadeDirection == 0 && scene->cueTime >= 120) {
                scene->cuePhase++;
            }
            break;
        case 3:
            scene->cuePhase++;
            break;
        case 4:
            switch (scene->cueSubPhase) {
                case 0: {
                    FaceMotion *track = &scene->playerFace;
                    SetEyeAnimation(track, 1, 0);
                    SetMouthAnimation(track, 0, 0);
                    RequestPlayerAnimation(0x92, 19, PLAYER_ANIMATION_RESTART);
                    scene->actorTimeData.data.motherZone75.loopsLeft = 3;
                    scene->actorTimeData.data.motherZone75.poseTimer = 0;
                    scene->cueSubPhase++;
                }
                case 1:
                    timer = scene->actorTimeData.data.motherZone75.poseTimer;
                    if (timer != 0) {
                        timer--;
                        scene->actorTimeData.data.motherZone75.poseTimer = timer;
                        if (scene->actorTimeData.data.motherZone75.poseSet == 0) {
                            if (timer == 0) {
                                RequestPlayerAnimation(0x92, 18, PLAYER_ANIMATION_RESTART);
                            } else {
                                RequestPlayerAnimation(0x92, 17, PLAYER_ANIMATION_RESTART);
                            }
                        } else if (timer == 0) {
                            RequestPlayerAnimation(0x92, 0, PLAYER_ANIMATION_RESTART);
                        } else {
                            RequestPlayerAnimation(0x92, 35, PLAYER_ANIMATION_RESTART);
                        }
                    } else {
                        if ((signed char)player->animationPose == 16) {
                            scene->actorTimeData.data.motherZone75.poseTimer = 18;
                            scene->actorTimeData.data.motherZone75.poseSet = 0;
                            break;
                        }
                        if ((signed char)player->animationPose == 34) {
                            scene->actorTimeData.data.motherZone75.poseTimer = 18;
                            scene->actorTimeData.data.motherZone75.poseSet = 1;
                            break;
                        }
                        if (((signed char)player->animationStatus & ANIMATION_FINISHED) != 0 &&
                            --scene->actorTimeData.data.motherZone75.loopsLeft == 0) {
                            RequestPlayerAnimation(0x93, 0, PLAYER_ANIMATION_RESTART);
                            scene->cueSubPhase++;
                            break;
                        }
                        MoveEntityLocal((EntityBody *)&g_player, 0, 0, 40);
                    }
                    if (scene->cueTime == 180) {
                        scene->cueSubPhase++;
                    }
                    scene->actorTimeData.data.motherZone75.lastPose = player->animationPose;
                    break;
                case 2:
                    RequestPlayerAnimation(0x92, scene->actorTimeData.data.motherZone75.lastPose,
                                           PLAYER_ANIMATION_RESTART);
                    break;
            }
            break;
    }
    if (scene->cueTime < 158 && (g_frameCounter & 0x1f) == 0) {
        model = CreateStageModel();
        if (model != 0) {
            model->flags = ENTITY_ACTIVE;
            model->type = 0x64;
            model->spawnFlags |= SPAWN_LATE_UPDATE;
            model->variant = 0;
            model->statsRow = 3;
            model->position.components.x.parts.units = 0;
            model->position.components.y.parts.units = -10;
            model->position.components.z.parts.units = -1488;
            model->spawn.settings.spawnSetting = 0;
            seed = NEXT_RANDOM2();
            model->spawn.settings.spawnSetting2 = ((char)(seed >> 4) & 0xf) + 8;
            model->spawn.settings.spawnSetting3 = 0xf;
            model->spawn.settings.spawnSetting4 = 0x20;
        }
    }
    if (g_frameCounter & 1)
        brightness = 48;
    else
        brightness = 32;
    color = brightness * 0xff;
    colorByte = color >> 8;
    EmitTexturedScreenPrimitive((color >> 9) | ((colorByte & 0xfe) << 7) | ((colorByte & 0xff) << 16) | 0x22000000);
    if ((g_frameCounter & 1) != 0) {
        StartCameraShake(CAMERA_SHAKE_FORCE, 256, 0);
    }
    StartVibration(0, 0x16e6e);
    if (scene->cueTime == 190) {
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}
