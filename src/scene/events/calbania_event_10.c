#include "calbania_event_setup.h"
#include "message_ids.h"
#include "player_views.h"
#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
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
#include "main_functions.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "race_state.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_timeline_blocks.h"
#include "shop_tables.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "calbania_city_scene_tables.h"
#include "screen_fade_state.h"
#include "runtime_startup.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_video_task.h"

/* 0x800E7C1C */
void CalbaniaEvent10_Part0Cue2(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            scene->phase = 1;
        case 1:
            if (scene->cueTime == 30) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800E7970 */
void CalbaniaEvent10_RunTimeline(EventScene *scene)
{
    void (*cueFunction)(void *scene);
    if (scene->timeline->part != 0xff) {
        cueFunction = scene->timeline->run;
        if (cueFunction != 0) {
            (*cueFunction)(scene);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
    AdvanceMotionTrack(&scene->playerFace);
}

/* 0x800E79DC */
void CalbaniaEvent10_RemoveEntitiesAndFinish(EventScene *scene)
{
    Player *player;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            if ((scene->flags & EVENT_SKIPPED) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
            }
            scene->phase++;
        case 1:
            scene->phase = 2;
            return;
        case 2:
            if (g_screenFadeDirection == 0) {
                ResetAllMessageBoxes(1);
                ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS |
                                       POOLS_AREA_ACTORS,
                                   POOLS_REMOVE);
                scene->phase = 3;
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                return;
            }
            break;
        case 3:
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player = &g_player;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = 1472;
            player->flags |= ENTITY_VISIBLE;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.y.parts.units = -640;
            player->position.components.z.parts.units = 224;
            player->rotation.heading = ANGLE_90;
            FinishEventScene();
    }
}

/* 0x800E7868 */
void CalbaniaEvent10_StartAndPlacePlayer(EventScene *scene)
{
    Player *player;
    FaceMotion *track;
    int playerBusy;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_calbaniaEvent10CameraScript, g_calbaniaEvent10Timeline);
            ResetSceneViewState();
            player = &g_player;
            player->previousTurnQuarter = 0;
            player->turnQuarter = 0;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = 1472;
            player->position.components.y.parts.units = -640;
            player->position.components.z.parts.units = 224;
            player->rotation.heading = ANGLE_90;
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            scene->phase = 1;
        case 1:
            playerBusy = TryEnterPlayerEventState();
            if (playerBusy == 0) {
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_calbaniaEvent10PlayerEyeAnimations,
                                          g_calbaniaEvent10PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                EVENT_START_STEP(scene, 1);
            }
            break;
    }
    AdvanceEventSceneTimeline();
}

/* 0x800E7B0C */
void CalbaniaEvent10_Part0Cue0(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            scene->phase = 1;
        case 1:
            if (scene->cueTime == 60) {
                OpenMessageBox(1, DIALOGUE_TEXT_TABLE, MESSAGE_KITO_VILLAGE_HIDE_MEGAMAN);
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800E7B94 */
void CalbaniaEvent10_Part0Cue1(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->phase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_KITO_VILLAGE_SHU_KIDNAPPED);
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            scene->phase = 1;
        case 1:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}
