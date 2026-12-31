#include "angles.h"
#include "area_transition.h"
#include "calbania_event_1d.h"
#include "camera.h"
#include "controller.h"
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
#include "main_disc.h"
#include "main_state_words.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_timeline_blocks.h"
#include "screen_fade_state.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800FD158 */
void CalbaniaEvent1D_PosePlayerAndWait(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            if (scene->cueTime == 80) {
                RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
                scene->phase = 1;
            }
            break;
        case 1:
            if (scene->cueTime == 461) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800FCFA0 */
void CalbaniaEvent1D_PosePlayerAndTalk(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            if (scene->cueTime == 66) {
                RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
                scene->phase = 1;
            }
            break;
        case 1:
            if (scene->cueTime == 271) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
    switch (scene->cueSubPhase) {
        case 0:
            SetEyeAnimation(&scene->playerFace, 0, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            scene->cueSubPhase++;
        case 1:
            if (scene->cueTime == 100) {
                SetEyeAnimation(&scene->playerFace, 1, 0);
                scene->cueSubPhase++;
            }
            break;
        case 2:
            if (scene->cueTime == 142) {
                SetMouthAnimation(&scene->playerFace, 1, 0);
                scene->cueSubPhase++;
            }
            break;
        case 3:
            if (scene->cueTime == 180) {
                SetMouthAnimation(&scene->playerFace, 0, 0);
                scene->cueSubPhase++;
            }
            break;
        case 4:
            if (scene->cueTime == 190) {
                SetMouthAnimation(&scene->playerFace, 1, 0);
                scene->cueSubPhase++;
            }
            break;
        case 5:
            if (scene->cueTime == 270) {
                SetMouthAnimation(&scene->playerFace, 0, 0);
                scene->cueSubPhase++;
            }
            break;
        case 6:
            if (scene->cueTime == 271) {
                SetEyeAnimation(&scene->playerFace, 0, 0);
                SetMouthAnimation(&scene->playerFace, 0, 0);
            }
            break;
    }
}

/* 0x800FD1DC */
void CalbaniaEvent1D_PlayerTalks(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
            scene->phase = 1;
            break;
        case 1:
            if (scene->cueTime == 20) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
    switch (scene->cueSubPhase) {
        case 0:
            SetEyeAnimation(&scene->playerFace, 0, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            scene->cueSubPhase = 1;
        case 1:
            if (scene->cueTime == 1) {
                SetEyeAnimation(&scene->playerFace, 1, 0);
                SetMouthAnimation(&scene->playerFace, 1, 0);
                scene->cueSubPhase = 2;
            }
            break;
        case 2:
            if (scene->cueTime != 271) {
                return;
            }
            SetEyeAnimation(&scene->playerFace, 0, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            return;
    }
}

/* 0x800FD338 */
void CalbaniaEvent1D_PlayerTalksAndFinish(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
            scene->phase = 1;
        case 1:
            if (scene->cueTime == 35) {
                EVENT_START_STEP(scene, 2);
                CalbaniaEvent1D_RemoveTwinsAndFinish(scene);
                return;
            }
            break;
    }
    switch (scene->cueSubPhase) {
        case 0:
            SetEyeAnimation(&scene->playerFace, 0, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            scene->cueSubPhase = 1;
        case 1:
            if (scene->cueTime == 1) {
                SetEyeAnimation(&scene->playerFace, 1, 0);
                SetMouthAnimation(&scene->playerFace, 1, 0);
                scene->cueSubPhase = 2;
            }
            break;
        case 2:
            if (scene->cueTime != 271) {
                return;
            }
            SetEyeAnimation(&scene->playerFace, 0, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            return;
    }
}

/* 0x800FCE6C */
void CalbaniaEvent1D_PlacePlayerAndWalkForward(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
            FIObjectPlaced(&g_player); /* frame interpolation */
            g_player.position.components.x.parts.units = -4576;
            g_player.position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)&g_player);
            g_player.position.components.z.parts.units = -1608;
            g_player.rotation.heading = ANGLE_270;
            scene->phase = 1;
        case 1:
            if (scene->cueTime == 140) {
                RequestPlayerAnimation(0x81, 24, PLAYER_ANIMATION_RESTART);
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            MoveEntityLocalWithoutExtraTurn(&g_player, 0, 0, -80);
            if (scene->cueTime == 180) {
                RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            if (scene->cueTime == 184) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800FCB1C */
void CalbaniaEvent1D_StartAndPlayVoice(EventScene *scene)
{
    FaceMotion *track;
    Player *player;
    uint8_t flags;
    int result;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_calbaniaEvent1DCameraScript, g_calbaniaEvent1DTimeline);
            ResetSceneViewState();
            player = &g_player;
            player->previousTurnQuarter = 0;
            player->turnQuarter = 0;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            AdvanceEventSceneTimeline();
            scene->flags |= EVENT_SKIP_LOCKED;
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            scene->phase = 1;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_calbaniaEvent1DPlayerEyeAnimations,
                                          g_calbaniaEvent1DPlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                scene->phase++;
                return;
            }
            break;
        case 2:
            PlayVoiceClip(0);
            scene->phase++;
            return;
        case 3:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                flags = scene->flags;
                EVENT_START_STEP(scene, 1);
                scene->flags = flags & ~EVENT_SKIP_LOCKED;
            }
    }
}

/* 0x800FCCF8 */
void CalbaniaEvent1D_RemoveTwinsAndFinish(EventScene *scene)
{
    ScreenFadeState *fade;
    int streamStatus;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            streamStatus = IsCurrentStreamPlaying();
            if (streamStatus != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            streamStatus = IsCurrentStreamStopped();
            if (streamStatus != 0) {
                if (scene->actorTimeData.data.calbania1D.keepCuePhase == 0) {
                    scene->phase = 2;
                    scene->cuePhase = 0;
                } else {
                    scene->phase = 2;
                }
            }
            scene->phase = 2;
            return;
        case 2:
            fade = &g_screenFadeState;
            if (fade->direction == 0) {
                scene->phase = 3;
                RemoveEventEntity(&g_calbaniaEvent1DEntities[0]);
                RemoveEventEntity(&g_calbaniaEvent1DEntities[1]);
                if (fade->overlay != 0) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                    return;
                }
            }
            break;
        case 3:
            if (g_areaTransition.state == 0) {
                ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS |
                                       POOLS_AREA_ACTORS,
                                   POOLS_REMOVE);
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                g_playerFlags |= ENTITY_VISIBLE;
                FinishEventScene();
            }
    }
}
