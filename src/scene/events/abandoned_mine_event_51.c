#include "abandoned_mine_scene_steps.h"
#include "angles.h"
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
#include "main_state_words.h"
#include "main_video_task.h"
#include "message_ids.h"
#include "player.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "message_functions.h"


/* 0x800FE3F4 */
void AbandonedMineEvent51_StartWalkingToJoe(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            break;
        case 60:
            g_sceneHeldButtons = player->forwardButton;
            break;
        case 80:
            AdvanceEventSceneCue(1);
            return;
    }
}

/* 0x800FE450 */
void AbandonedMineEvent51_TalkWithInjuredJoe(EventScene *scene)
{
    Player *player = &g_player;
    int messageBoxStatus;
    Actor *actor;
    switch (scene->phase) {
        case 0:
            if (scene->cueTime < 2) {
                MoveEntityLocalWithoutExtraTurn(player, 0, 0, -512);
            } else {
                scene->phase++;
            }
            break;
        case 1:
            if (scene->cueTime == 21) {
                g_sceneHeldButtons = 0;
                scene->phase++;
            }
            break;
        case 2:
            if (scene->cueTime == 50) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_TOO_DANGEROUS);
                scene->phase++;
            }
            break;
        case 3:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_TO_THE_SURFACE);
                scene->phase++;
            }
            break;
        case 4:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_BIG_REAVERBOT_AWAKE);
                scene->phase++;
            }
            break;
        case 5:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_ARE_YOU_ALL_RIGHT);
                scene->phase++;
            }
            break;
        case 6:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_IS_HE);
                scene->phase++;
            }
            break;
        case 7:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_JUST_PASSED_OUT);
                scene->phase++;
            }
            break;
        case 8:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                scene->phase = 0;
                AdvanceEventSceneCue(1);
            }
    }
    actor = scene->entitiesData.actors[0];
    if (IsGameFlagSet(0x681) != 0) {
        if (*(signed char *)&actor->animationStatus == -1) {
            actor->spawn.settings.spawnSetting2 = 2;
            SetGameFlag(0x682);
        }
    } else if (IsGameFlagSet(0x680) != 0) {
        actor->spawn.settings.spawnSetting2 = 1;
        SetGameFlag(0x681);
    }
}

/* 0x800FE160 */
void AbandonedMineEvent51_RespawnEntitiesAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            scene->phase++;
        case 1:
            if ((scene->flags & EVENT_SKIPPED) != 0) {
                if (g_screenFadeDirection != 0) {
                    return;
                }
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
            }
            scene->phase++;
        case 2:
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            ResetAllMessageBoxes(1);
            SpawnStageEntities(g_abandonedMineEvent51Entities, 3);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xfdf00000;
            player->position.components.y.value = 0xffff0000;
            player->position.components.z.value = 0x4f50000;
            player->rotation.heading = 1920;
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            SetPendingDiscFileSeek(0x67);
            FinishEventScene();
            break;
    }
}

/* 0x800FDF38 */
void AbandonedMineEvent51_StartAndPlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    int playerBusy;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_abandonedMineEvent51Commands, g_abandonedMineEvent51Timeline);
            ResetSceneViewState();
            scene->phase = 1;
        case 1:
            playerBusy = TryEnterPlayerEventState();
            if (playerBusy == 0) {
                ReleasePlayerFromEvent();
                player->position.components.x.value = 0xfac00000;
                player->position.components.y.value = 0xffff0000;
                player->position.components.z.value = 0;
                player->rotation.heading = 3120;
                player->previousTurnQuarter = 0;
                player->turnQuarter = 0;
                *(uint32_t *)&player->rotationOffset = 0;
                *(uint32_t *)&player->rotationOffset.roll = 0;
                player->eyeFrame = 0;
                player->mouthFrame = 0;
                g_sceneHeldButtons = 0;
                EVENT_START_STEP(scene, 1);
            }
            break;
    }
    AdvanceEventSceneTimeline();
}

/* 0x800FE280 */
void AbandonedMineEvent51_WalkPlayerForward(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        /* Any number below 20 compiles the same here. */
        case 0:
            break;
        case 20:
            g_sceneHeldButtons = player->forwardButton;
            break;
        case 55:
            g_sceneHeldButtons = 0;
            return;
    }
}

/* 0x800FE2CC */
void AbandonedMineEvent51_StopAndTurnPlayer(EventScene *scene)
{
    int result;
    EntityBody *player = (EntityBody *)&g_player;
    switch (scene->phase) {
        case 0:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
                return;
            }
            break;
        case 1:
            if (scene->cueTime == 20) {
                RequestPlayerAnimation(3, 0, PLAYER_ANIMATION_RESTART);
                scene->actorTimeData.data.abandonedMine.bodyHeading = 1920;
                scene->actorTimeData.data.abandonedMine.lookHeading = 1920;
                scene->actorTimeData.data.abandonedMine.speed = 128;
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 23) {
                scene->phase++;
                return;
            }
            break;
        case 3:
            result = TurnEntityToward(player, scene->actorTimeData.data.abandonedMine.bodyHeading, 128);
            if (result == 0) {
                ReleasePlayerFromEvent();
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                scene->phase = 0;
                AdvanceEventSceneCue(1);
            }
    }
}
