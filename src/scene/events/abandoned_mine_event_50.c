#include "abandoned_mine_scene_steps.h"
#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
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
#include "main_state_words.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "mother_zone_scene_steps.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_scene_state.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_shared_values.h"
#include "state_tables.h"
#include "title_screen.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_development_weapon_list.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800FDDC0 */
void AbandonedMineEvent50_RideElevatorAndFadeOut(EventScene *scene)
{
    EntityBody *player = (EntityBody *)&g_player;
    switch (scene->phase) {
        case 0:
            scene->actorTimeData.data.abandonedMine.speed = 0;
            scene->actorTimeData.data.abandonedMine.moving = 0;
            scene->phase++;
            break;
        case 1:
            if (scene->cueTime >= 10) {
                scene->actorTimeData.data.abandonedMine.moving = 1;
                scene->phase++;
            }
            break;
        case 2:
            if (scene->cueTime >= 70) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                scene->phase++;
            }
            break;
        case 3:
            if (g_screenFadeDirection == 0) {
                scene->phase = 0;
                scene->actorTimeData.data.abandonedMine.moving = 0;
                AdvanceEventSceneCue(1);
            }
    }
    if (scene->actorTimeData.data.abandonedMine.moving != 0) {
        if (scene->actorTimeData.data.abandonedMine.speed < 48) {
            scene->actorTimeData.data.abandonedMine.speed += 4;
        }
        MoveEntityLocal(scene->entitiesData.bodies[1], 0, scene->actorTimeData.data.abandonedMine.speed, 0);
        MoveEntityLocal(player, 0, scene->actorTimeData.data.abandonedMine.speed, 0);
    }
}

/* 0x800FD574 */
void AbandonedMineEvent50_RunTimelineAndTurnHead(EventScene *scene)
{
    short turnStep;
    Player *player = &g_player;
    void (*cueFunction)(void *scene);
    int headingDelta;
    int skipRequested;
    scene->actorTimeData.actor.actorPart = scene->part;
    scene->actorTimeData.actor.actorCue = scene->cue;
    scene->actorTimeData.actor.actorTime = scene->cueTime;
    if (scene->timeline->part != 0xff) {
        cueFunction = scene->timeline->run;
        if (cueFunction != 0) {
            (*cueFunction)(scene);
        }
        skipRequested = TrySkipEventScene();
        if (skipRequested != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    headingDelta = ((uint32_t)player->rotation.heading + (uint32_t)player->upperBodyTurnTarget & ANGLE_MASK) -
                   (scene->actorTimeData.data.abandonedMine.lookHeading & ANGLE_MASK);
    if (headingDelta + 2048U > ANGLE_360) {
        headingDelta = (-headingDelta ^ 0xfffU) + 1;
    }
    turnStep = scene->actorTimeData.data.abandonedMine.speed;
    if (headingDelta < -((int)turnStep >> 1)) {
        player->upperBodyTurnTarget += turnStep;
        if ((short)player->upperBodyTurnTarget > 768) {
            player->upperBodyTurnTarget = 768;
            AdvanceEventSceneTimeline();
            return;
        }
    } else if (headingDelta > (int)turnStep >> 1) {
        player->upperBodyTurnTarget -= turnStep;
        if ((short)player->upperBodyTurnTarget < -768) {
            player->upperBodyTurnTarget = -768;
        }
    }
    AdvanceEventSceneTimeline();
}

/* 0x800FDA64 */
void AbandonedMineEvent50_TalkWithRoll(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->phase) {
        case 0:
            if (scene->cueTime == 10) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_NEWER_PASSAGE);
                scene->phase++;
                return;
            }
            break;
        case 1:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_ASK_ABOUT_REAVERBOTS);
                scene->phase++;
                return;
            }
            break;
        case 2:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_WEAK_LIFE_SIGNS);
                scene->phase++;
                return;
            }
            break;
        case 3:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_ROLL_WAIT_HERE);
                scene->phase++;
                return;
            }
            break;
        case 4:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_ROLL_BUT);
                scene->phase++;
                return;
            }
            break;
        case 5:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_MEGAMAN_SAYS_ROLL);
                scene->phase++;
                return;
            }
            break;
        case 6:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_GOOD_LUCK);
                scene->phase++;
                return;
            }
            break;
        case 7:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                scene->phase = 0;
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800FD82C */
void AbandonedMineEvent50_PlacePlayerAndWalkForward(EventScene *scene)
{
    Player *player = &g_player;
    int playerBusy;
    switch (scene->phase) {
        case 0:
            player->flags &= ~(ENTITY_ACTIVE | ENTITY_VISIBLE);
            scene->phase++;
        case 1:
            if (g_stageSharedValues.abandonedMine.area1Character != 0) {
                if (g_stageSharedValues.abandonedMine.area1Character->velocity.z != 0) {
                    return;
                }
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0xf4b0000;
                player->position.components.y.value = 0xffff0000;
                player->position.components.z.value = 0;
                player->rotation.heading = ANGLE_270;
                player->airborne = 0;
                player->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
                scene->phase++;
            } else {
                scene->phase++;
            }
            return;
        case 2:
            g_abandonedMineEvent50CueStart = scene->cueTime;
            g_sceneHeldButtons = PLAYER_DATA(player)->buttonMap.buttons[0];
            scene->phase++;
            return;
        case 3:
            if (scene->cueTime - g_abandonedMineEvent50CueStart == 5) {
                if (g_stageSharedValues.abandonedMine.area1Character != 0) {
                    g_stageSharedValues.abandonedMine.area1Character->spawn.settings.spawnSetting3 = 1;
                }
                scene->phase++;
                return;
            }
            break;
        case 4:
            if (scene->cueTime - g_abandonedMineEvent50CueStart == 26) {
                g_sceneHeldButtons = 0;
                scene->phase++;
                return;
            }
            break;
        case 5:
            playerBusy = TryEnterPlayerEventState();
            if (playerBusy == 0) {
                scene->phase = 0;
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800FD488 */
void AbandonedMineEvent50_StartAndStopPlayer(EventScene *scene)
{
    Player *player = &g_player;
    int playerBusy;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(0xb6a, POOLS_REMOVE);
            BeginEventSceneTimeline(g_abandonedMineEvent50Commands, g_abandonedMineEvent50Timeline);
            ResetSceneViewState();
            scene->phase = 1;
            AdvanceEventSceneTimeline();
            break;
        case 1:
            playerBusy = TryEnterPlayerEventState();
            if (playerBusy == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                ReleasePlayerFromEvent();
                player->velocity.z = 0;
                player->velocity.y = 0;
                player->velocity.x = 0;
                player->acceleration.z = 0;
                player->acceleration.y = 0;
                player->acceleration.x = 0;
                player->previousTurnQuarter = 0;
                player->turnQuarter = 0;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                g_sceneHeldButtons = 0;
                EVENT_START_STEP(scene, 1);
                return;
            }
            break;
    }
}

/* 0x8010166C (US 0x80101694) */
EventStep g_abandonedMineEvent50Timeline[7] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, AbandonedMineEvent50_PlacePlayerAndWalkForward),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, AbandonedMineEvent50_TurnPlayerAndHead),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, AbandonedMineEvent50_TalkWithRoll),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, AbandonedMineEvent50_TurnPlayerTowardElevator),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, AbandonedMineEvent50_WalkOntoElevator),
    EVENT_STEP(0, 5, EVENT_UNTIL_TOLD, AbandonedMineEvent50_RideElevatorAndFadeOut),
    EVENT_END,
};

/* 0x800FD6C4 */
void AbandonedMineEvent50_ChangeAreaAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            scene->phase++;
        case 1:
            if (g_screenFadeDirection == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            ResetAllMessageBoxes(1);
            transition->state = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0xf;
            transition->area = 5;
            transition->posX = 7168;
            transition->posY = -1;
            transition->posZ = 0;
            transition->angle = ANGLE_90;
            transition->fadeIn = 0xff;
            transition->fadeOut = 2;
            scene->phase++;
        case 3:
            if (transition->state == 0) {
                player->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                FinishEventScene();
            }
    }
}

/* 0x800FDCA8 */
void AbandonedMineEvent50_WalkOntoElevator(EventScene *scene)
{
    Player *player = &g_player;
    EntityBody *actor;
    int playerBusy;
    uint32_t heading;
    switch (scene->phase) {
        case 0:
            scene->phase++;
        case 1:
            if (scene->cueTime == 10) {
                g_sceneHeldButtons = player->forwardButton;
                scene->phase++;
            }
            break;
        case 2:
            if (scene->cueTime == 24) {
                g_sceneHeldButtons = 0;
                scene->phase++;
            }
            break;
        case 3:
            playerBusy = TryEnterPlayerEventState();
            if (playerBusy == 0) {
                scene->phase = 0;
                AdvanceEventSceneCue(1);
            }
    }
    if (scene->cueTime > 10) {
        actor = g_stageSharedValues.abandonedMine.area1Character;
        if (actor != 0) {
            heading = GetHeadingTo(&actor->position.coordinates, &player->position.coordinates);
            TurnEntityToward(actor, (int32_t)((heading + ANGLE_180) << 20) >> 20, 64);
        }
    }
}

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

/* 0x800FD988 */
void AbandonedMineEvent50_TurnPlayerAndHead(EventScene *scene)
{
    EntityBody *player = (EntityBody *)&g_player;
    int turning;
    switch (scene->phase) {
        case 0:
            scene->phase++;
        case 1:
            if (scene->cueTime == 1) {
                scene->actorTimeData.data.abandonedMine.bodyHeading = 2744;
                scene->actorTimeData.data.abandonedMine.lookHeading = 2384;
                scene->actorTimeData.data.abandonedMine.speed = 64;
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 4) {
                scene->phase++;
                return;
            }
            break;
        case 3:
            turning = TurnEntityToward(player, scene->actorTimeData.data.abandonedMine.bodyHeading, 64);
            if (turning == 0) {
                scene->phase = 0;
                AdvanceEventSceneCue(1);
            }
    }
}
