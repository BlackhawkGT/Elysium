#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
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
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "title_screen.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "calinca_city_scene_entities.h"
#include "screen_fade_state.h"
#include "player_scene_state.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"

/* 0x800E7BE4 */
void CalincaEvent4E_LookAround(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            scene->actorTimeData.data.look.heading = 0;
            scene->actorTimeData.data.look.turnSpeed = 64;
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            scene->phase = 1;
        case 1:
            switch (scene->cuePhase) {
                case 2:
                    break;
                case 0:
                    if (scene->cueTime == 15) {
                        scene->actorTimeData.data.look.heading = 3328;
                        scene->actorTimeData.data.look.turnSpeed = 16;
                        scene->cuePhase = 1;
                    }
                    break;
                case 1:
                    if (scene->cueTime == 33) {
                        scene->actorTimeData.data.look.heading = 3936;
                        scene->actorTimeData.data.look.turnSpeed = 4;
                        scene->cuePhase = 2;
                    }
                    break;
            }
            if (scene->cueTime == 150) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800E7AE4 */
void CalincaEvent4E_RemoveEntityAndFinish(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            scene->phase++;
        case 1:
            scene->phase = 2;
            return;
        case 2:
            if (g_screenFadeState.direction == 0) {
                RemoveEventEntity(&g_calincaEvent4EEntity);
                scene->phase = 3;
                if (g_screenFadeState.overlay != 0) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                    return;
                }
            }
            break;
        case 3:
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            g_player.flags |= ENTITY_VISIBLE;
            FinishEventScene();
    }
}

/* 0x800E78C0 */
void CalincaEvent4E_StartAndHoldPlayer(EventScene *scene)
{
    void *track;
    int playerBusy;
    switch (scene->phase) {
        case 0: {
            Player *player;
            BeginEventSceneTimeline(g_calincaEvent4ECameraScript, g_calincaEvent4ETimeline);
            ResetSceneViewState();
            player = &g_player;
            player->previousTurnQuarter = 0;
            player->turnQuarter = 0;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            scene->phase = 1;
        }
        case 1:
            playerBusy = TryEnterPlayerEventState();
            if (playerBusy == 0) {
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_flutterEvent4CPlayerEyeAnimations,
                                          g_flutterEvent4CPlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                EVENT_START_STEP(scene, 1);
            }
            break;
    }
    AdvanceEventSceneTimeline();
}
