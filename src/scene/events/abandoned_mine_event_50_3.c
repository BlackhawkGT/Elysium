#include "frame_counter.h"
#include "angles.h"
#include "area_transition.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "title_screen.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_development_weapon_list.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "entity_allocators.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_video_task.h"
#include "mother_zone_scene_steps.h"

/* 0x800FDBC8 */
void AbandonedMineEvent50_TurnPlayerTowardElevator(EventScene *scene)
{
    Player *player = &g_player;
    int turning;
    switch (scene->phase) {
        case 0:
            scene->phase++;
        case 1:
            if (scene->cueTime == 30) {
                scene->actorTimeData.data.abandonedMine.bodyHeading = ANGLE_270;
                scene->actorTimeData.data.abandonedMine.lookHeading = ANGLE_270;
                scene->actorTimeData.data.abandonedMine.speed = 64;
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 33) {
                scene->phase++;
                return;
            }
            break;
        case 3:
            turning = TurnEntityToward((EntityBody *)player, scene->actorTimeData.data.abandonedMine.bodyHeading, 64);
            if (turning == 0) {
                scene->phase++;
                return;
            }
            break;
        case 4:
            ReleasePlayerFromEvent();
            scene->phase = 0;
            AdvanceEventSceneCue(1);
    }
}

/* 0x800F7FE0 */
void MotherZoneEvent6D_PlayerTalksAndFadeToWhite(EventScene *scene)
{
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
    }
    switch (scene->cuePhase) {
        case 0:
            switch (scene->cueTime) {
                case 0:
                    RequestPlayerAnimation(0x8c, 0, PLAYER_ANIMATION_RESTART);
                    HoldPlayerEyes(&scene->playerFace, 0x21);
                    HoldPlayerMouth(&scene->playerFace, 0x1e);
                    return;
                case 40:
                    SetMouthAnimation(&scene->playerFace, 2, 0);
                    return;
                case 130:
                    SetEyeAnimation(&scene->playerFace, 5, 0);
                    SetMouthAnimation(&scene->playerFace, 2, 0);
                    return;
                case 200:
                    RequestPlayerAnimation(0x8d, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 4, 0);
                    SetMouthAnimation(&scene->playerFace, 3, 0);
                    return;
                case 260:
                    SetMouthAnimation(&scene->playerFace, 3, 0);
                    return;
                case 67:
                case 142:
                case 240:
                case 290:
                    HoldPlayerMouth(&scene->playerFace, 0x1e);
                    return;
                case 320:
                    HoldPlayerEyes(&scene->playerFace, 0x1e);
                    HoldPlayerMouth(&scene->playerFace, 0x21);
                    return;
                case 350:
                    StartScreenFade(FADE_OUT_TO_WHITE_SLOWER, 0);
                    scene->flags |= EVENT_SKIP_LOCKED;
                    scene->cuePhase++;
                    break;
            }
            break;
        case 1:
            if (g_screenFadeDirection == 0) {
                EVENT_START_STEP(scene, 2);
            }
            break;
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
