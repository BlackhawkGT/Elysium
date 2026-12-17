#include "angles.h"
#include "camera.h"
#include "controller.h"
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
#include "main_disc.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "area_transition.h"
#include "player_struct.h"
#include "scene_event_helpers.h"
#include "opening_event_cues.h"
#include "entity_allocators.h"
#include "position_spot.h"
#include "event_scene_views.h"
#include "saul_kada_event_5c.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_state_words.h"
#include "main_video_task.h"

/* 0x800E833C */
void SaulKadaEvent5C_PlayPlayerAnimations80And81(EventScene *scene)
{
    switch (scene->cueTime) {
        case 0:
            RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 290:
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            break;
    }
}

/* 0x800E83BC */
void SaulKadaEvent5C_RemoveUnitsOnCue2(EventScene *scene)
{
    if (scene->cueTime == 0) {
        ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_GROUP1_UNITS | POOLS_AREA_UNITS, POOLS_REMOVE);
    }
}

/* 0x800E83EC */
void SaulKadaEvent5C_RemoveUnitsOnCue3(EventScene *scene)
{
    if (scene->cueTime == 0) {
        ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_GROUP1_UNITS | POOLS_AREA_UNITS, POOLS_REMOVE);
    }
}

/* 0x800E8154 */
void SaulKadaEvent5C_RunSkippableTimeline(EventScene *scene)
{
    void (*playCue)(void *scene);
    if (scene->timeline->part != 0xff) {
        playCue = scene->timeline->run;
        if (playCue != 0) {
            (*playCue)(scene);
        }
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
            AdvanceEventSceneTimeline();
            return;
        }
    } else {
        EVENT_START_STEP(scene, 2);
        SaulKadaEvent5C_PlacePlayerAndFinish(scene);
    }
    AdvanceEventSceneTimeline();
}

/* 0x800E7FEC */
void SaulKadaEvent5C_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_saulKadaEvent5CCameraScript, g_saulKadaEvent5CTimeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0x8800000;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0x8000000;
            player->rotation.heading = 1664;
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            AdvanceEventSceneTimeline();
            QueueVoiceClipSeek(8);
            scene->phase++;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
                return;
            }
            break;
        case 2:
            QueueDiscVoiceClip(8);
            scene->phase++;
            return;
        case 3:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                scene->actorTimeData.data.saulKadaVoice.voiceStarted = 1;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800E8384 */
void SaulKadaEvent5C_PlayPlayerAnimation82(EventScene *scene)
{
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
        RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
    }
}

/* 0x800E81F0 */
void SaulKadaEvent5C_PlacePlayerAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                scene->phase++;
            }
            return;
        case 2:
            scene->phase++;
            return;
        case 3:
            if (g_screenFadeDirection == 0) {
                if (scene->flags & EVENT_SKIPPED) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                }
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0xfb000000;
                player->flags |= ENTITY_VISIBLE;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.y.value = 0xffff0000;
                player->position.components.z.value = 0xf7000000;
                player->rotation.heading = 2048;
                player->airborne = 0;
                FinishEventScene();
            }
    }
}

/* 0x800E897C */
void SaulKada_SpawnFallingDebris(PositionSpot *position, uint8_t variant, int settingsIndex)
{
    int16_t *settings;
    Unit *unit;
    settings = g_saulKadaFallingDebrisSettings[settingsIndex];
    unit = CreateStageUnit();
    if (unit != 0) {
        uint8_t spawnFlags = unit->spawnFlags;
        int16_t *data = unit->data.halves;
        unit->flags = ENTITY_ACTIVE;
        unit->type = 0x1c;
        unit->variant = variant;
        unit->spawnFlags |= 6;
        /* The copied spot also fills the 2 bytes after the unit's position. */
        ((UnitPlacementData *)unit)->spawn.position = *position;
        unit->spawn.values.spawnValue = settings[1];
        unit->spawn.values.spawnValue2 = settings[2];
        data[0] = 0;
        data[1] = settings[0];
        data[2] = 0;
        data[4] = settings[3];
        data[5] = settings[4];
        data[6] = settings[5];
    }
}

/* 0x800E841C */
void SaulKadaEvent5C_DropFirstDebris(EventScene *scene)
{
    EntityBody *actor = scene->entitiesData.bodies[0];
    if (scene->cuePhase == 0 && -2304 < actor->position.components.z.parts.units) {
        SetMapPieceState(g_mapCells[g_mapCellCountX * (59 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (59 - g_mapCellMinZ) + (60 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (59 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
        SaulKada_SpawnFallingDebris(&g_saulKadaEvent5CFallingDebrisSpot1, 1, 0);
        SaulKada_SpawnFallingDebris(&g_saulKadaEvent5CFallingDebrisSpot2, 1, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (62 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (62 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
        scene->cuePhase++;
    }
    switch (scene->cueTime) {
        case 39:
            EVENT_RESET_CUE_PHASES(scene);
            break;
    }
}

/* 0x800E8638 */
void SaulKadaEvent5C_DebrisFallsAsPlayerLeaps(EventScene *scene)
{
    Player *player = &g_player;
    EntityBody *actor;
    actor = scene->entitiesData.bodies[0];
    switch (scene->cuePhase) {
        case 0:
            if (IsGameFlagSet(0x58f) == 0) {
                SpawnEventEntity(g_saulKadaEvent5CLeopordo1);
            }
            if (IsGameFlagSet(0x590) == 0) {
                SpawnEventEntity(g_saulKadaEvent5CLeopordo2);
            }
            if (IsGameFlagSet(0x591) == 0) {
                SpawnEventEntity(g_saulKadaEvent5CLeopordo3);
            }
            scene->cuePhase++;
        case 1:
            if (actor->position.components.z.parts.units > 768) {
                SpawnEventEntity(g_saulKadaEvent5CSpawner);
                scene->cuePhase++;
            }
            break;
        case 2:
            if (actor->position.components.z.parts.units > 1280) {
                SetMapPieceState(g_mapCells[g_mapCellCountX * (66 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute,
                                 1);
                SetMapPieceState(g_mapCells[g_mapCellCountX * (66 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute,
                                 1);
                SaulKada_SpawnFallingDebris(&g_saulKadaEvent5CFallingDebrisSpot3, 2, 2);
                SaulKada_SpawnFallingDebris(&g_saulKadaEvent5CFallingDebrisSpot4, 2, 3);
                SaulKada_SpawnFallingDebris(&g_saulKadaEvent5CFallingDebrisSpot5, 2, 4);
                SaulKada_SpawnFallingDebris(&g_saulKadaEvent5CFallingDebrisSpot6, 2, 5);
                SaulKada_SpawnFallingDebris(&g_saulKadaEvent5CFallingDebrisSpot7, 2, 6);
                SaulKada_SpawnFallingDebris(&g_saulKadaEvent5CFallingDebrisSpot8, 2, 7);
                scene->cuePhase++;
            }
            break;
        case 3:
            if (actor->position.components.z.parts.units > 2304) {
                SpawnEventEntity(&g_saulKadaEvent5CSpawner2);
                SpawnEventEntity(&g_saulKadaEvent5CSpawner3);
                scene->cuePhase++;
            }
            break;
    }
    switch (scene->cueSubPhase) {
        case 0:
            if (scene->cueTime == 10) {
                RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
                scene->cueSubPhase++;
            }
            break;
        case 1:
            if (scene->cueTime != 23) {
                return;
            }
            RequestPlayerAnimation(0x14, 0, PLAYER_ANIMATION_RESTART);
            player->rotation.heading = 3072;
            player->velocity.y = -416;
            scene->cueSubPhase++;
        case 2:
            player->velocity.y += 32;
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, player->velocity.y, -576);
            break;
    }
}

/* 0x800FE1D4 */
EventStep g_saulKadaEvent5CTimeline[7] = {
    EVENT_STEP(0, 0, 335, SaulKadaEvent5C_PlayPlayerAnimations80And81),
    EVENT_STEP(0, 1, 174, SaulKadaEvent5C_PlayPlayerAnimation82),
    EVENT_STEP(0, 2, 60, SaulKadaEvent5C_RemoveUnitsOnCue2),
    EVENT_STEP(0, 3, 40, SaulKadaEvent5C_RemoveUnitsOnCue3),
    EVENT_STEP(0, 4, 40, SaulKadaEvent5C_DropFirstDebris),
    EVENT_STEP(0, 5, 130, SaulKadaEvent5C_DebrisFallsAsPlayerLeaps),
    EVENT_END,
};
