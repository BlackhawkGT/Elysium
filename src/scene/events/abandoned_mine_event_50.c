#include "angles.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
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
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_scene_state.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "event_scene_views.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "abandoned_mine_scene_steps.h"
#include "main_state_words.h"
#include "player_struct.h"
#include "stage_shared_values.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_video_task.h"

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
