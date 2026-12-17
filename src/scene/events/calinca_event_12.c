#include "calinca_event_setup.h"
#include "message_ids.h"
#include "player_views.h"
#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "drache_ships.h"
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
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_functions.h"
#include "main_state_words.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_scene_state.h"
#include "player_struct.h"
#include "race_state.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "scene_timeline_blocks.h"
#include "screen_fade_state.h"
#include "shop_tables.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_map_views.h"
#include "world_units.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"

/* 0x800E7AD4 */
void CalincaEvent12_Part0Cue0(EventScene *scene)
{
    int messageStatus;
    switch (scene->phase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_D_DOCTOR_SAYS_REST);
            scene->phase = 1;
        case 1:
            messageStatus = GetMessageBoxStatus(0);
            if (messageStatus == 0) {
                scene->phase = 2;
                EVENT_RESET_CUE_PHASES(scene);
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_D_HELP_GRAMPS);
                return;
            }
            break;
        case 2:
            messageStatus = GetMessageBoxStatus(0);
            if (messageStatus == 0) {
                scene->phase = 3;
                EVENT_RESET_CUE_PHASES(scene);
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_D_DID_WE_WAKE_YOU);
                return;
            }
            break;
        case 3:
            messageStatus = GetMessageBoxStatus(0);
            if (messageStatus == 0) {
                scene->phase = 4;
                EVENT_RESET_CUE_PHASES(scene);
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_D_THANK_YOU);
                return;
            }
            break;
        case 4:
            messageStatus = GetMessageBoxStatus(0);
            if (messageStatus == 0) {
                scene->phase = 5;
                EVENT_RESET_CUE_PHASES(scene);
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_D_GET_FLUTTER_READY);
                return;
            }
            break;
        case 5:
            messageStatus = GetMessageBoxStatus(0);
            if (messageStatus == 0) {
                scene->phase = 6;
                EVENT_RESET_CUE_PHASES(scene);
                scene->actorTimeData.data.calinca12.wait = 50;
                return;
            }
            break;
        case 6:
            scene->actorTimeData.data.calinca12.wait--;
            if (scene->actorTimeData.data.calinca12.wait == 0) {
                EVENT_START_STEP(scene, 2);
                CalincaEvent12_RemoveEntityAndFinish(scene);
            }
    }
}

/* 0x800E7988 */
void CalincaEvent12_RemoveEntityAndFinish(EventScene *scene)
{
    int streamStatus;
    ScreenFadeState *fade;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            streamStatus = IsCurrentStreamPlaying();
            if (streamStatus != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            if ((scene->flags & EVENT_SKIPPED) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
            }
        case 1:
        case 2:
        case 3:
            fade = &g_screenFadeState;
            if (fade->direction == 0) {
                scene->phase = 4;
                ResetAllMessageBoxes(1);
                RemoveEventEntity(g_calincaEvent12Entity);
                if (fade->overlay != 0) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                    return;
                }
            }
            break;
        case 4:
            if (g_areaTransition.state == 0) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                g_playerFlags |= ENTITY_VISIBLE;
                SetPendingDiscFileSeek(-1);
                FinishEventScene();
            }
    }
}

/* 0x800E77F0 */
void CalincaEvent12_StartAndPlacePlayer(EventScene *scene)
{
    Player *player;
    FaceMotion *track;
    int playerBusy;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_calincaEvent12CameraScript, g_calincaEvent12Timeline);
            ResetSceneViewState();
            player = &g_player;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = -16;
            player->position.components.y.parts.units = 0;
            player->position.components.z.parts.units = 64;
            player->rotation.heading = 2744;
            player->previousTurnQuarter = 0;
            player->turnQuarter = 0;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            scene->phase = 1;
        case 1:
            playerBusy = TryEnterPlayerEventState();
            if (playerBusy == 0) {
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_calincaEvent12PlayerEyeAnimations,
                                          g_calincaEvent12PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                EVENT_START_STEP(scene, 1);
            }
            break;
    }
    AdvanceEventSceneTimeline();
}
