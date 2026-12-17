#include "player_struct.h"
#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "drache_ships.h"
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
#include "long_vector_views.h"
#include "main_disc.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_scene_state.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_timeline_blocks.h"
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
#include "calinca_city_scene_entities.h"
#include "screen_fade_state.h"
#include "sound_names.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_resource_updates.h"

/* 0x800EFF94 */
void CalincaEvent4F_StartAndPlacePlayer(EventScene *scene)
{
    void *track;
    Player *player;
    int playerBusy;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_calincaEvent4FCameraScript, g_calincaEvent4FTimeline);
            ResetSceneViewState();
            player = &g_player;
            player->previousTurnQuarter = 0;
            player->turnQuarter = 0;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = 320;
            player->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)player);
            player->position.components.z.parts.units = -16;
            player->rotation.heading = 896;
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            scene->phase = 1;
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
        case 1:
            playerBusy = TryEnterPlayerEventState();
            if (playerBusy == 0) {
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_calincaEvent4FPlayerEyeAnimations,
                                          g_calincaEvent4FPlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                EVENT_START_STEP(scene, 1);
            }
            break;
    }
    AdvanceEventSceneTimeline();
}

/* 0x800F072C */
void CalincaEvent4F_RollReactsAndFinish(EventScene *scene)
{
    int result;
    switch (scene->phase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_A_FATHER_NOT_HERE);
            scene->phase = 1;
            break;
        case 1:
            break;
        default:
            return;
    }
    switch (scene->cuePhase) {
        case 0:
            scene->actorTimeData.data.look.heading = 896;
            scene->actorTimeData.data.look.turnSpeed = 96;
            scene->cuePhase++;
        case 1:
            result = TurnEntityToward((struct EntityBody *)&g_player, 544, 64);
            if (result == 0) {
                scene->cuePhase++;
            }
            break;
        case 2:
            result = GetMessageBoxStatus(0);
            if (result != 0) {
                return;
            }
            scene->phase = 0;
            EVENT_START_STEP(scene, 2);
            CalincaEvent4F_SwapEntitiesAndFinish(scene);
            break;
    }
}

/* 0x800F0610 */
void CalincaEvent4F_HearFatherWentToRuins(EventScene *scene)
{
    int messageBoxStatus;
    if (scene->phase == 0) {
        switch (scene->cuePhase) {
            case 0:
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_A_DAD_WENT_TO_RUINS);
                scene->cuePhase++;
                break;
            case 1:
                break;
            default:
                return;
        }
        messageBoxStatus = GetMessageBoxStatus(0);
        if (messageBoxStatus == 0) {
            scene->phase = 0;
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
        }
        return;
    }
}

/* 0x800F0348 */
void CalincaEvent4F_LookAround(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            scene->phase = 1;
        case 1:
            switch (scene->cuePhase) {
                case 2:
                    break;
                case 0:
                    if (scene->cueTime == 30) {
                        scene->actorTimeData.data.look.heading = 2048;
                        scene->actorTimeData.data.look.turnSpeed = 128;
                        scene->cuePhase = 1;
                    }
                    break;
                case 1:
                    if (scene->cueTime == 40) {
                        scene->actorTimeData.data.look.heading = 768;
                        scene->actorTimeData.data.look.turnSpeed = 32;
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

/* 0x800F042C */
void CalincaEvent4F_WalkInAndMeetChild(EventScene *scene)
{
    int messageStatus;
    Player *player;
    switch (scene->phase) {
        case 0:
            player = &g_player;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = -176;
            player->position.components.y.parts.units = 0;
            player->position.components.z.parts.units = 336;
            player->rotation.heading = 4080;
            scene->actorTimeData.data.look.heading = 4080;
            scene->actorTimeData.data.look.turnSpeed = 64;
            scene->phase = 1;
            break;
        case 1:
            switch (scene->cuePhase) {
                case 0:
                    if (scene->cueTime == 30) {
                        RequestPlayerAnimation(2, 6, PLAYER_ANIMATION_RESTART);
                        scene->cuePhase++;
                        return;
                    }
                    break;
                case 1:
                    MovePositionAtHeading(&g_player.position.coordinates, 4080, 0, 0, -40);
                    if (scene->cueTime == 108) {
                        RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                        scene->actorTimeData.data.look.heading = 768;
                        scene->actorTimeData.data.look.turnSpeed = 64;
                        OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_A_JUST_LIKE_BLUEPRINT);
                        scene->cuePhase++;
                        return;
                    }
                    break;
                case 2:
                    messageStatus = GetMessageBoxStatus(0);
                    if (messageStatus == 0) {
                        scene->cuePhase++;
                        OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_A_WHO_ARE_YOU);
                        return;
                    }
                    break;
                case 3:
                    messageStatus = GetMessageBoxStatus(0);
                    if (messageStatus == 0) {
                        scene->actorTimeData.data.look.body.delay = 5;
                        scene->actorTimeData.data.look.heading = 3328;
                        scene->cuePhase++;
                        scene->actorTimeData.data.look.turnSpeed = 96;
                        return;
                    }
                    break;
                case 4:
                    scene->actorTimeData.data.look.body.delay--;
                    if (scene->actorTimeData.data.look.body.delay == 0) {
                        scene->phase = 0;
                        EVENT_RESET_CUE_PHASES(scene);
                        SpawnEventEntity(&g_calincaEvent4FEntities[1]);
                        AdvanceEventSceneCue(1);
                        return;
                    }
            }
            break;
    }
}

/* 0x800E7DC8 */
void RunEventTimelineAndTurnPlayerHead(EventScene *scene)
{
    Player *player;
    short turnSpeed;
    void (*playCue)(void *scene);
    int headingDelta;
    int skipped;
    if (scene->timeline->part != 0xff) {
        playCue = scene->timeline->run;
        if (playCue != 0) {
            (*playCue)(scene);
        }
        skipped = TrySkipEventScene();
        if (skipped != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    player = &g_player;
    headingDelta = ((int)player->rotation.heading + (int)player->upperBodyTurnTarget & ANGLE_MASK) -
                   (scene->actorTimeData.data.look.heading & ANGLE_MASK);
    if (headingDelta + 2048U > ANGLE_360) {
        headingDelta = (-headingDelta ^ 0xfffU) + 1;
    }
    turnSpeed = scene->actorTimeData.data.look.turnSpeed;
    if (headingDelta < -(turnSpeed >> 1)) {
        player->upperBodyTurnTarget += turnSpeed;
        if ((short)player->upperBodyTurnTarget > 768) {
            player->upperBodyTurnTarget = 768;
        }
    } else if (headingDelta > turnSpeed >> 1) {
        player->upperBodyTurnTarget -= turnSpeed;
        if ((short)player->upperBodyTurnTarget < -768) {
            player->upperBodyTurnTarget = -768;
        }
    }
    AdvanceEventSceneTimeline();
    AdvanceMotionTrack(&scene->playerFace);
}

/* 0x800F06A0 */
void CalincaEvent4F_AskChildAboutJoe(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->phase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_A_DAD_MEANS_JOE);
            scene->phase = 1;
            break;
        case 1:
            if (scene->cuePhase == 0) {
                messageBoxStatus = GetMessageBoxStatus(0);
                if (messageBoxStatus == 0) {
                    scene->phase = 0;
                    EVENT_RESET_CUE_PHASES(scene);
                    AdvanceEventSceneCue(1);
                    return;
                }
            }
            break;
    }
}

/* 0x800F01E8 */
void CalincaEvent4F_SwapEntitiesAndFinish(EventScene *scene)
{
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
            if (g_screenFadeState.direction == 0) {
                ResetAllMessageBoxes(1);
                scene->phase = 3;
                ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS |
                                       POOLS_AREA_ACTORS,
                                   POOLS_REMOVE);
                RemoveEventEntity(&g_calincaEvent4FEntities[0]);
                RemoveEventEntity(&g_calincaEvent4FEntities[1]);
                SpawnEventEntity(&g_calincaEvent4FEntities[2]);
                SpawnEventEntity(&g_calincaEvent4FEntities[3]);
                if (g_screenFadeState.overlay != 0) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                    return;
                }
            }
            break;
        case 3:
            g_player.rotation.heading = 1024;
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            g_player.flags |= ENTITY_VISIBLE;
            FinishEventScene();
            PlaySoundAlways(MUSIC_YOSYONKE_CITY);
    }
}
