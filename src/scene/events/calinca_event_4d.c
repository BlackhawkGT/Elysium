#include "angles.h"
#include "calinca_arrival_scene_steps.h"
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
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "item_ids.h"
#include "items.h"
#include "long_vector_views.h"
#include "main_disc.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_scene_state.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_timeline_blocks.h"
#include "screen_fade_state.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

void CalincaEvent4D_SpawnEntityAndFinish(EventScene *scene);

/* 0x800E7F84 */
void CalincaEvent4D_JoeLeavesThroughDoor(EventScene *scene)
{
    EntityPosition soundSpot;
    switch (scene->phase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_THEY_NEVER_LISTEN);
            scene->actorTimeData.data.look.heading = 0;
            scene->actorTimeData.data.look.turnSpeed = 32;
            scene->phase = 1;
        case 1:
            if (scene->cueTime >= 140 && GetMessageBoxStatus(0) == 0) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            break;
    }
    switch (scene->cueSubPhase) {
        case 0:
            scene->actorTimeData.data.look.doorSoundDelay = 80;
            scene->cueSubPhase++;
            break;
        case 1:
            if (--scene->actorTimeData.data.look.doorSoundDelay == 0) {
                scene->actorTimeData.data.look.doorSoundDelay = 50;
                soundSpot.x.parts.units = -432;
                soundSpot.y.parts.units = 0;
                soundSpot.z.parts.units = 256;
                PlaySoundAt(SOUND_SWINGING_DOOR_OPEN, &soundSpot);
                scene->cueSubPhase++;
            }
            break;
        case 2:
            if (--scene->actorTimeData.data.look.doorSoundDelay == 0) {
                soundSpot.x.parts.units = -432;
                soundSpot.y.parts.units = 0;
                soundSpot.z.parts.units = 256;
                PlaySoundAt(SOUND_SWINGING_DOOR_SHUT, &soundSpot);
                scene->cueSubPhase++;
            }
            break;
    }
}

/* 0x800E7E64 */
void CalincaEvent4D_JoeSaysGoodbye(EventScene *scene)
{
    int messageStatus;
    switch (scene->phase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_JOE_MUST_GO);
            scene->phase = 1;
        case 1:
            messageStatus = GetMessageBoxStatus(0);
            if (messageStatus == 0) {
                scene->phase = 2;
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_SETTLE_DOWN);
                return;
            }
            break;
        case 2:
            messageStatus = GetMessageBoxStatus(0);
            if (messageStatus == 0) {
                scene->phase = 3;
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_LOOK_AFTER_MARIA);
                return;
            }
            break;
        case 3:
            messageStatus = GetMessageBoxStatus(0);
            if (messageStatus == 0) {
                SetGameFlag(0x680);
                scene->phase = 4;
                scene->actorTimeData.data.look.body.delay = 16;
                return;
            }
            break;
        case 4:
            scene->actorTimeData.data.look.body.delay--;
            if (scene->actorTimeData.data.look.body.delay == 0) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800E80D8 */
void CalincaEvent4D_RollRecognizesJoe(EventScene *scene)
{
    int turning;
    int boxStatus;
    switch (scene->phase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_ROLL_KNOWS_HIM);
            scene->actorTimeData.data.look.heading = 0;
            scene->actorTimeData.data.look.turnSpeed = 0;
            scene->actorTimeData.data.look.body.delay = 0;
            scene->phase = 1;
        case 1:
            switch (scene->cuePhase) {
                case 0:
                    scene->actorTimeData.data.look.heading = 2416;
                    scene->actorTimeData.data.look.body.delay = 4;
                    scene->actorTimeData.data.look.turnSpeed = 128;
                    scene->cuePhase = 1;
                case 1:
                    scene->actorTimeData.data.look.body.delay--;
                    if (scene->actorTimeData.data.look.body.delay != 0) {
                        break;
                    }
                    scene->actorTimeData.data.look.body.heading = 1904;
                    scene->cuePhase = 2;
                case 2:
                    turning = TurnEntityToward((struct EntityBody *)&g_player,
                                               scene->actorTimeData.data.look.body.heading, 64);
                    if (turning == 0) {
                        scene->cuePhase = 3;
                        return;
                    }
                    break;
                case 3:
                    boxStatus = GetMessageBoxStatus(0);
                    if (boxStatus == 0) {
                        RemoveEventEntity(g_calincaEvent4DCue3Entity);
                        scene->phase = 2;
                        OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_REALLY);
                        return;
                    }
            }
            break;
        case 2:
            boxStatus = GetMessageBoxStatus(0);
            if (boxStatus == 0) {
                scene->phase = 3;
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_LONG_AGO);
                return;
            }
            break;
        case 3:
            boxStatus = GetMessageBoxStatus(0);
            if (boxStatus == 0) {
                scene->phase = 4;
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_SHOP_GREETING);
                return;
            }
            break;
        case 4:
            boxStatus = GetMessageBoxStatus(0);
            if (boxStatus == 0) {
                scene->phase = 5;
                scene->cuePhase = 0;
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_YES_WE_ARE);
                return;
            }
            break;
        case 5:
            switch (scene->cuePhase) {
                case 0:
                    scene->actorTimeData.data.look.heading = 768;
                    scene->actorTimeData.data.look.turnSpeed = 160;
                    scene->cuePhase = 1;
                    break;
                case 1:
                    break;
                default:
                    return;
            }
            boxStatus = GetMessageBoxStatus(0);
            if (boxStatus == 0) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            return;
    }
}

/* 0x800E7DCC */
void CalincaEvent4D_WarnJoeNotToDig(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_DONT_GO_JOE);
            scene->phase = 1;
            SetEyeAnimation(&scene->playerFace, 1, 0);
        case 1:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800E84E4 */
void CalincaEvent4D_AskForMachineParts(EventScene *scene)
{
    int messageBoxStatus;
    switch (scene->phase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_ASK_ABOUT_DIAGRAM);
            SetEyeAnimation(&scene->playerFace, 1, 0);
            scene->phase = 1;
        case 1:
            if (scene->cueTime >= 80) {
                messageBoxStatus = GetMessageBoxStatus(0);
                if (messageBoxStatus == 0) {
                    scene->phase = 0;
                    EVENT_RESET_CUE_PHASES(scene);
                    AdvanceEventSceneCue(1);
                }
            }
    }
}

/* 0x800E8740 */
void CalincaEvent4D_RollRunsOutAndFinish(EventScene *scene)
{
    EntityPosition soundPosition;
    switch (scene->phase) {
        case 0:
            scene->actorTimeData.data.look.heading = 3072;
            scene->actorTimeData.data.look.turnSpeed = 32;
            scene->actorTimeData.data.look.body.delay = 4;
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_ROLL_WAIT);
            scene->phase = 1;
        case 1:
            if (--scene->actorTimeData.data.look.body.delay != 0) {
                break;
            }
            scene->actorTimeData.data.look.body.heading = 256;
            scene->phase = 2;
        case 2:
            if (TurnEntityToward((struct EntityBody *)&g_player, (int)scene->actorTimeData.data.look.body.heading,
                                 128) == 0) {
                scene->phase = 3;
            }
            break;
        case 3:
            if (scene->cueTime >= 80 && GetMessageBoxStatus(0) == 0) {
                RemoveEventEntity(g_calincaEvent4DCue7Entity);
                EVENT_START_STEP(scene, 2);
                CalincaEvent4D_SpawnEntityAndFinish(scene);
                return;
            }
            break;
    }
    switch (scene->cueSubPhase) {
        case 0:
            scene->actorTimeData.data.look.doorSoundDelay = 35;
            scene->cueSubPhase++;
            break;
        case 1:
            if (--scene->actorTimeData.data.look.doorSoundDelay == 0) {
                scene->actorTimeData.data.look.doorSoundDelay = 30;
                soundPosition.x.parts.units = -432;
                soundPosition.y.parts.units = 0;
                soundPosition.z.parts.units = 256;
                PlaySoundAt(SOUND_SWINGING_DOOR_OPEN, &soundPosition);
                scene->cueSubPhase++;
                return;
            }
            break;
        case 2:
            if (--scene->actorTimeData.data.look.doorSoundDelay == 0) {
                soundPosition.x.parts.units = -432;
                soundPosition.y.parts.units = 0;
                soundPosition.z.parts.units = 256;
                PlaySoundAt(SOUND_SWINGING_DOOR_SHUT, &soundPosition);
                scene->cueSubPhase++;
                return;
            }
            break;
    }
}

/* 0x800E7C9C */
void CalincaEvent4D_SpawnEntityAndFinish(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            scene->phase++;
            if ((scene->flags & EVENT_SKIPPED) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
            }
        case 1:
            scene->phase = 2;
            return;
        case 2: {
            ScreenFadeState *fade = &g_screenFadeState;
            if (fade->direction == 0) {
                ResetAllMessageBoxes(1);
                ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS |
                                       POOLS_AREA_ACTORS,
                                   POOLS_REMOVE);
                SpawnEventEntity(g_calincaEvent4DEntity);
                scene->phase = 3;
                if (fade->overlay != 0) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                    return;
                }
            }
            break;
        }
        case 3:
            g_player.rotation.heading = 3072;
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            g_playerFlags |= ENTITY_VISIBLE;
            FinishEventScene();
    }
}

/* 0x800E831C */
void CalincaEvent4D_WalkPlayerToShopkeeper(EventScene *scene)
{
    EntityPosition *playerPosition;
    uint32_t headingFromSpot;
    EntityPosition spot = {0}; /* original stack */
    switch (scene->phase) {
        case 0:
            scene->actorTimeData.data.look.heading = 896;
            scene->actorTimeData.data.look.turnSpeed = 160;
            scene->phase = 1;
            break;
        case 1:
            break;
        default:
            return;
    }
    spot.x.parts.units = 32;
    spot.y.parts.units = -16;
    spot.z.parts.units = -176;
    playerPosition = (EntityPosition *)&g_playerPosXUnsigned;
    headingFromSpot = GetHeadingTo(&spot, playerPosition);
    switch (scene->cuePhase) {
        case 0:
            TurnEntityToward(&g_playerEntity, headingFromSpot, 64);
            if (scene->cueTime == 5) {
                RequestPlayerAnimation(2, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase = 1;
                return;
            }
            break;
        case 1:
            TurnEntityToward(&g_playerEntity, headingFromSpot, 64);
            MovePositionAtHeading(playerPosition, headingFromSpot, 0, 0, -80);
            if (scene->cueTime == 42) {
                scene->cuePhase = 2;
                return;
            }
            break;
        case 2:
            TurnEntityToward(&g_playerEntity, 1024, 16);
            MovePositionAtHeading(playerPosition, headingFromSpot, 0, 0, -80);
            if (scene->cueTime == 45) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_KEEP_IF_PLAYING);
                scene->cuePhase = 3;
                return;
            }
            break;
        case 3:
            if (scene->cueTime == 110) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800E7A58 */
void CalincaEvent4D_StartAndPlacePlayer(EventScene *scene)
{
    Player *player;
    void *track;
    int playerBusy;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_calincaEvent4DCameraScript, g_calincaEvent4DTimeline);
            ResetSceneViewState();
            player = &g_player;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = 240;
            player->position.components.y.parts.units = -16;
            player->position.components.z.parts.units = -144;
            player->rotation.heading = 1024;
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
                InitializeDualMotionTrack(track, g_calincaEvent4DPlayerEyeAnimations,
                                          g_calincaEvent4DPlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                EVENT_START_STEP(scene, 1);
            }
            break;
    }
    AdvanceEventSceneTimeline();
}

/* 0x800E8580 */
void CalincaEvent4D_LearnJoeKnowsRollsFather(EventScene *scene)
{
    int result;
    switch (scene->phase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_FRIENDS_OF_JOE);
            scene->phase = 1;
        case 1:
            result = GetMessageBoxStatus(0);
            if (result == 0) {
                scene->phase = 2;
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_DONT_THINK_SO);
                return;
            }
            break;
        case 2:
            result = GetMessageBoxStatus(0);
            if (result == 0) {
                scene->phase = 3;
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_SEEN_IN_JOES_LAB);
                return;
            }
            break;
        case 3:
            result = GetMessageBoxStatus(0);
            if (result == 0) {
                scene->phase = 4;
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_B_JOE_KNOWS_FATHER);
                return;
            }
            break;
        case 4:
            switch (scene->cuePhase) {
                case 0:
                    scene->actorTimeData.data.look.heading = 3840;
                    scene->actorTimeData.data.look.turnSpeed = 128;
                    scene->actorTimeData.data.look.body.delay = 4;
                    scene->cuePhase = 1;
                case 1:
                    scene->actorTimeData.data.look.body.delay--;
                    if (scene->actorTimeData.data.look.body.delay != 0) {
                        break;
                    }
                    scene->actorTimeData.data.look.body.heading = 256;
                    scene->cuePhase = 2;
                case 2:
                    result = TurnEntityToward((struct EntityBody *)&g_player,
                                              scene->actorTimeData.data.look.body.heading, 128);
                    if (result == 0) {
                        scene->cuePhase = 3;
                        return;
                    }
                    break;
                case 3:
                    result = GetMessageBoxStatus(0);
                    if (result == 0) {
                        scene->phase = 0;
                        EVENT_RESET_CUE_PHASES(scene);
                        AdvanceEventSceneCue(1);
                    }
            }
    }
}
