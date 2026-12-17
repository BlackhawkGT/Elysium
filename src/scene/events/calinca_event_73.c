#include "message_ids.h"
#include "player_struct.h"
#include "struct_copies.h"
#include "angles.h"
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
#include "map_piece.h"
#include "player.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "scene_timeline_blocks.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "calinca_event_73_steps.h"
#include "event_scene_views.h"
#include "scene_data.h"
#include "calinca_event_73_data.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_resource_updates.h"
#include "message_functions.h"


/* 0x800E8568 */
void CalincaEvent73_Part1Cue3(EventScene *scene)
{
    if ((scene->phase == 0) && (scene->cueTime == 90)) {
        scene->phase = 0;
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
        scene->entitiesData.bodies[2]->spawn.settings.spawnSetting2 = 1;
    }
}

/* 0x800E812C */
void CalincaEvent73_Part0Cue2(EventScene *scene)
{
    if (scene->cueTime == 0) {
        scene->entitiesData.bodies[3]->step = 3;
        scene->entitiesData.bodies[3]->turnSpeed = SWINGING_DOOR_DATA(scene->entitiesData.models[3])->openAngle / 17;
        scene->entitiesData.bodies[3]->turnAcceleration = -2;
    }
}

/* 0x800E8368 */
void CalincaEvent73_Part1Cue1(EventScene *scene)
{
    EntityPosition soundSpot;
    switch (scene->phase) {
        case 0:
            break;
        case 1:
            scene->phase = 0;
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
            return;
    }
    switch (scene->cueSubPhase) {
        case 0:
            scene->actorTimeData.data.calinca73.doorSoundDelay = 80;
            scene->cueSubPhase++;
            return;
        case 1:
            if (--scene->actorTimeData.data.calinca73.doorSoundDelay == 0) {
                scene->actorTimeData.data.calinca73.doorSoundDelay = 30;
                soundSpot.x.parts.units = -432;
                soundSpot.y.parts.units = 0;
                soundSpot.z.parts.units = 256;
                PlaySoundAt(SOUND_SWINGING_DOOR_OPEN, &soundSpot);
                scene->cueSubPhase++;
            }
            break;
        case 2:
            if (--scene->actorTimeData.data.calinca73.doorSoundDelay == 0) {
                soundSpot.x.parts.units = -432;
                soundSpot.y.parts.units = 0;
                soundSpot.z.parts.units = 256;
                PlaySoundAt(SOUND_SWINGING_DOOR_SHUT, &soundSpot);
                scene->cueSubPhase++;
            }
            break;
        case 3:
            RemoveEventEntity(g_calincaEvent73Entity);
            scene->actorTimeData.data.calinca73.wait = 80;
            scene->cueSubPhase++;
            return;
        case 4:
            if (--scene->actorTimeData.data.calinca73.wait == 0) {
                scene->phase = 1;
                scene->cueSubPhase++;
                return;
            }
        case 5:
            return;
    }
}

/* 0x800EED1C */
void WalkPlayerSlowlyThroughDoor(EventScene *scene)
{
    Player *player = &g_player;
    int32_t cueTime;
    cueTime = scene->cueTime;
    if (cueTime == 0) {
        g_sceneHeldButtons = player->forwardButton | player->skateButton;
        RequestPlayerAnimation(2, 8, PLAYER_ANIMATION_RESTART);
        player->rotation.heading += 227;
        SAVE_PREVIOUS_FACING(player);
    } else {
        if (cueTime == 1) {
            ReleasePlayerFromEvent();
            MoveEntityLocalWithoutExtraTurn(player, 0, 0, -12);
            return;
        }
        if (cueTime >= 17) {
            MoveEntityLocalWithoutExtraTurn(player, 0, 0, -40);
        }
    }
    MoveEntityLocalWithoutExtraTurn(player, 0, 0, -12);
}

/* 0x800E80D4 */
void CalincaEvent73_Part0Cue0(EventScene *scene)
{
    if (scene->cueTime == 0) {
        RequestPlayerAnimation(0x53, 0, PLAYER_ANIMATION_RESTART);
    }
}

/* 0x800E8108 */
void CalincaEvent73_Part0Cue1(EventScene *scene)
{
    if (scene->cueTime == 0) {
        scene->entitiesData.bodies[3]->step = 1;
    }
}

/* 0x800E85C0 */
void CalincaEvent73_Part1Cue4(EventScene *scene)
{
    if ((scene->phase == 0) && (scene->cueTime == 100)) {
        EVENT_START_STEP(scene, 2);
        CalincaEvent73_ChangeStageAndUnlockDoors(scene);
    }
}

/* 0x800E84CC */
void CalincaEvent73_Part1Cue2(EventScene *scene)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int messageBoxStatus;
    int phase = scene->phase;
    switch (phase) {
        case 0:
            if (scene->cueTime == 120) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_D_TEN_YEARS_AGO);
                scene->phase = 1;
            }
            break;
        case 1:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                scene->entitiesData.bodies[2]->spawn.settings.spawnSetting2 = phase;
                return;
            }
            break;
    }
}

/* 0x800E7C68 */
void CalincaEvent73_PlaceDoorAndPlayer(EventScene *scene)
{
    Model *door;
    FaceMotion *track;
    Player *player = &g_player;
    EntityPosition spot;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int16_t heading;
    int16_t quadrant;
    int sine, cosine;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            ResetAllMessageBoxes(1);
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            door = CreateCommonModel();
            if (door == 0) {
                return;
            }
            door->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
            door->type = 1;
            door->variant = 3;
            door->spawn.owner = 0;
            door->position.components.x.value = 0;
            door->position.components.y.value = 0;
            door->position.components.z.value = WORLD_UNITS(-352);
            scene->entitiesData.models[3] = door;
            BeginEventSceneTimeline(g_calincaEvent73CameraScript, g_calincaEvent73Timeline);
            ResetSceneViewState();
            spot = door->position.coordinates;
            scene->actorTimeData.data.calinca73.doorPiece = GetMapCellAt(&spot)->attribute & 0x7ff;
            SetMapPieceFlagBit(scene->actorTimeData.data.calinca73.doorPiece, 1);
            heading = 0;
            quadrant = heading >> 10;
            cosine = g_calincaEvent73DoorDirections[quadrant + 1];
            sine = g_calincaEvent73DoorDirections[quadrant];
            spot.x.parts.units += -36 * sine + 124 * cosine;
            spot.z.parts.units += -36 * cosine - 124 * sine;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.coordinates = spot;
            player->previousPosition = player->position.coordinates;
            if (TestEntityMapCollision((EntityBody *)player) != 0) {
                MoveEntityWithMapCollision((EntityBody *)player);
            }
            spot.y.parts.units = GetEntityFloorHeight((EntityBody *)player);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.coordinates = spot;
            player->previousPosition = player->position.coordinates;
            player->rotation.roll = 0;
            player->rotation.pitch = 0;
            player->rotation.heading = heading;
            SAVE_PREVIOUS_FACING(player);
            scene->phase = 1;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_calincaEvent73PlayerEyeAnimations,
                                          g_calincaEvent73PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                EVENT_START_STEP(scene, 1);
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
            }
            break;
    }
}
