#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "callbacks.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_functions.h"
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
#include "game_bin_functions.h"
#include "game_bin_gameplay.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_functions.h"
#include "main_state_words.h"
#include "main_video.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_data.h"
#include "message_functions.h"
#include "message_ids.h"
#include "mine_saul_scene_entries.h"
#include "minimap_runtime_state.h"
#include "model_animation.h"
#include "packet_tags.h"
#include "player.h"
#include "player_data.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "player_weapon_aim_views.h"
#include "player_weapon_fire_tables.h"
#include "race_state.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "screen_fade_state.h"
#include "shop_tables.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_map_views.h"
#include "world_units.h"

/* 0x800FF050 */
void AbandonedMineEvent54_WalkInAndStop(EventScene *scene)
{
    Player *player = &g_player;
    int playerBusy;
    switch (scene->cueTime) {
        case 0:
            g_sceneHeldButtons = player->forwardButton;
            break;
        case 17:
            g_sceneHeldButtons = 0;
            break;
        case 27:
            scene->phase = 1;
            break;
    }
    if (scene->phase != 0) {
        playerBusy = TryEnterPlayerEventState();
        if (playerBusy == 0) {
            scene->phase = 0;
            AdvanceEventSceneCue(1);
        }
    }
}

/* 0x800FF28C */
void AbandonedMineEvent54_PlacePlayerAndWalkIn(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xff480000;
            player->position.components.y.value = 0xffff0000;
            player->position.components.z.value = 0x1eb0000;
            player->rotation.heading = 1749;
            g_sceneHeldButtons = player->forwardButton;
            break;
        case 27:
            g_sceneHeldButtons = 0;
            return;
        case 37:
            AdvanceEventSceneCue(1);
            return;
    }
}

/* 0x800FF1F0 */
void AbandonedMineEvent54_CallToRollAndWalkOver(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_WHY_ARE_YOU_HERE);
            break;
        case 40:
            ReleasePlayerFromEvent();
            g_sceneHeldButtons = player->forwardButton;
            break;
        case 79:
            AdvanceEventSceneCue(1);
            ResetMessageBox(0, 0);
            break;
    }
}

/* 0x800FF324 */
void AbandonedMineEvent54_TalkWithRollAndJoe(EventScene *scene)
{
    uint32_t messageBoxStatus;
    Actor *actor;
    switch (scene->phase) {
        case 0:
            if (scene->cueTime == 10) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_CANT_LEAVE_HIM);
                scene->phase++;
            }
            break;
        case 1:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_TAKE_HIM_BACK);
                scene->phase++;
            }
            break;
        case 2:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_MAN_SAYS_WAIT);
                scene->phase++;
                actor = scene->entitiesData.actors[1];
                actor->spawn.settings.spawnSetting3 = 0x40;
            }
            break;
        case 3:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_GET_THE_REFRACTOR);
                scene->phase++;
            }
            break;
        case 4:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_ABANDONED_MINE_ROGER);
                scene->phase++;
            }
            break;
        case 5:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                scene->phase = 0;
                AdvanceEventSceneCue(1);
            }
    }
    actor = scene->entitiesData.actors[0];
    if (IsGameFlagSet(0x684) != 0) {
        if ((signed char)actor->animationStatus == -1) {
            actor->spawn.settings.spawnSetting2 = 0;
            SetGameFlag(0x685);
        }
    } else if (IsGameFlagSet(0x683) != 0) {
        actor->spawn.settings.spawnSetting2 = 3;
        SetGameFlag(0x684);
    }
}

/* 0x800FEF20 */
void AbandonedMineEvent54_LockDoorsAndFinish(EventScene *scene)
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
            SpawnStageEntities(g_abandonedMineEvent54Entities, 3);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xfdca0000;
            player->position.components.y.value = 0xffff0000;
            player->position.components.z.value = 0x4f20000;
            player->rotation.heading = 1749;
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            SetGameFlag(FLAG_ALL_DOORS_LOCKED);
            IncrementSceneCommandCounter();
            SetPendingDiscFileSeek(0x11b);
            FinishEventScene();
            break;
    }
}

/* 0x800FEDA8 */
void AbandonedMineEvent54_StartAndPlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    int playerBusy;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_abandonedMineEvent54Commands, g_abandonedMineEvent54Timeline);
            ResetSceneViewState();
            scene->phase = 1;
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
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0x5000000;
                player->position.components.y.value = 0xffff0000;
                player->position.components.z.value = 0;
                player->rotation.heading = ANGLE_90;
                g_controller0.held = 0;
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800FF0F8 */
void AbandonedMineEvent54_TurnPlayerAndHead(EventScene *scene)
{
    EntityBody *player = (EntityBody *)&g_player;
    int turning;
    switch (scene->phase) {
        case 0:
            scene->phase++;
        case 1:
            if (scene->cueTime == 10) {
                RequestPlayerAnimation(3, 0, PLAYER_ANIMATION_RESTART);
                scene->actorTimeData.data.abandonedMine.bodyHeading = ANGLE_135;
                scene->actorTimeData.data.abandonedMine.lookHeading = ANGLE_135;
                scene->actorTimeData.data.abandonedMine.speed = 96;
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 13) {
                scene->phase++;
                return;
            }
            break;
        case 3:
            turning = TurnEntityToward(player, scene->actorTimeData.data.abandonedMine.bodyHeading, 96);
            if (turning == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                scene->phase = 0;
                AdvanceEventSceneCue(1);
            }
    }
}
