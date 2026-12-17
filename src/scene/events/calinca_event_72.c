#include "calinca_event_setup.h"
#include "message_ids.h"
#include "player_views.h"
#include "angles.h"
#include "dialogue_event.h"
#include "drache_ships.h"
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
#include "menu_data.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "event_scene_views.h"
#include "scene_timeline_blocks.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "screen_fade_state.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"

/* 0x800E7F50 */
void CalincaEvent72_FadeAndFinish(EventScene *scene)
{
    ScreenFadeState *fade;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            scene->phase++;
            if ((scene->flags & EVENT_SKIPPED) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
            }
        case 1:
            scene->phase = 2;
            break;
        case 2:
            fade = &g_screenFadeState;
            if (fade->direction == 0) {
                ResetAllMessageBoxes(1);
                scene->phase = 3;
                if (fade->overlay != 0) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                }
            }
            break;
        case 3:
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            g_playerFlags |= ENTITY_VISIBLE;
            FinishEventScene();
            break;
    }
}

/* 0x800E8064 */
void CalincaEvent72_WaitForCueTime60(EventScene *scene)
{
    if ((scene->phase == 0) && (scene->cueTime == 60)) {
        scene->phase = 0;
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800E8134 */
void CalincaEvent72_TurnHead(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            scene->actorTimeData.data.look.heading = 768;
            scene->actorTimeData.data.look.turnSpeed = 96;
            scene->phase = 1;
        case 1:
            if (scene->cueTime == 40) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800E81A4 */
void CalincaEvent72_WaitForCueTime10(EventScene *scene)
{
    if ((scene->phase == 0) && (scene->cueTime == 10)) {
        scene->phase = 0;
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800E80AC */
void CalincaEvent72_StandAndShowMessage(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_CITY_ROLL_HEADS_BACK);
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

/* 0x800E7D10 */
void CalincaEvent72_StartAndPlacePlayer(EventScene *scene)
{
    Player *player;
    void *track;
    int playerBusy;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_calincaEvent72CameraScript, g_calincaEvent72Timeline);
            ResetSceneViewState();
            player = &g_player;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = 4768;
            player->position.components.y.parts.units = 0;
            player->position.components.z.parts.units = -7152;
            player->rotation.heading = 2736;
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
                InitializeDualMotionTrack(track, g_calincaEvent72PlayerEyeAnimations,
                                          g_calincaEvent72PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                EVENT_START_STEP(scene, 1);
            }
            break;
    }
    AdvanceEventSceneTimeline();
}
