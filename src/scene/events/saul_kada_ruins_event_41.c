#include "angles.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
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
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_spot.h"
#include "render_functions.h"
#include "saul_kada_ruins_scene_steps.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800FD8FC */
void SaulKadaRuinsEvent41_PlayerSpeaksBriefly(EventScene *scene)
{
    if (scene->cueTime == 10) {
        RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
        SetMouthAnimation(&scene->playerFace, 1, 0);
    }
    if (scene->cueTime == 30) {
        SetMouthAnimation(&scene->playerFace, 0, 0);
    }
}

/* 0x800FD608 */
void SaulKadaRuinsEvent41_DropStalactite(EventScene *scene)
{
    Model *actor;
    switch (scene->cueTime) {
        case 10:
            actor = scene->entitiesData.models[0];
            actor->step = 1;
            actor->phase = 0;
            return;
        case 105:
            StartCameraShake(CAMERA_SHAKE_FORCE, 4096, 0);
            SaulKadaRuinsEvent41_SpawnSmoke(&g_saulKadaRuinsEvent41RisingSmokeSpots[0]);
            SaulKadaRuinsEvent41_SpawnSmoke(&g_saulKadaRuinsEvent41RisingSmokeSpots[1]);
            SaulKadaRuinsEvent41_SpawnSmoke(&g_saulKadaRuinsEvent41RisingSmokeSpots[2]);
            return;
        case 115:
            SetGameFlag(0x683);
            return;
        case 120:
            StartCameraShake(CAMERA_SHAKE_FORCE, 0, 0);
            return;
        case 160:
            AdvanceEventSceneCue(1);
    }
}

/* 0x800FD9D8 */
void SaulKadaRuinsEvent41_PlayerTalks(EventScene *scene)
{
    switch (scene->cueTime) {
        case 100:
            SetEyeAnimation(&scene->playerFace, 1, 0);
            return;
        case 120:
            SetEyeAnimation(&scene->playerFace, 2, 0);
            SetMouthAnimation(&scene->playerFace, 2, 0);
            return;
        case 222:
            SetMouthAnimation(&scene->playerFace, 3, 0);
            return;
        case 250:
            SetEyeAnimation(&scene->playerFace, 3, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            return;
        case 342:
            RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
    }
}

/* 0x800FD0F4 */
void SaulKadaRuinsEvent41_StartAndSpawnStalactites(EventScene *scene)
{
    Player *player = &g_player;
    void *track;
    int result;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
            ResetAllMessageBoxes(1);
            scene->phase = 1;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                player->eyeFrame = 0;
                player->mouthFrame = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0xfc000000;
                player->position.components.y.value = 0;
                player->position.components.z.value = 0x4000000;
                player->rotation.heading = 0;
                RequestPlayerAnimation(0x50, 0, PLAYER_ANIMATION_RESTART);
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_saulKadaRuinsEvent41PlayerEyeAnimations,
                                          g_saulKadaRuinsEvent41PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                BeginEventSceneTimeline(g_saulKadaRuinsEvent41CameraScript, g_saulKadaRuinsEvent41Timeline);
                AdvanceEventSceneTimeline();
                StartCameraShake(CAMERA_SHAKE_FORCE, 512, 0);
                SpawnEventEntity(&g_saulKadaRuinsEvent41Stalactite[0]);
                SpawnEventEntity(&g_saulKadaRuinsEvent41Stalactite[1]);
                SpawnEventEntity(&g_saulKadaRuinsEvent41Stalactite[2]);
                SpawnEventEntity(&g_saulKadaRuinsEvent41Stalactite[3]);
                SpawnEventEntity(&g_saulKadaRuinsEvent41Stalactite[4]);
                SpawnEventEntity(&g_saulKadaRuinsEvent41Stalactite[5]);
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            result = AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS);
            if (result != 0 && (g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0x16);
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(1);
                scene->phase = 4;
                return;
            }
            break;
        case 4:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                scene->step = 1;
                scene->phase = 0;
            }
    }
}

/* 0x800FD870 */
void SaulKadaRuinsEvent41_DoNothing(void *unused)
{
}

/* 0x800FD8F4 */
void SaulKadaRuinsEvent41_DoNothing2(void *unused)
{
}

/* 0x80101894 */
SceneWord g_saulKadaRuinsEvent41CameraScript[81] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(-1054, -176, -452),
    SCENE_CAMERA_ANGLE(2048, 3968, 625),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(-1038, -368, 252),
    SCENE_CAMERA_ANGLE(2048, 144, 625),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(-955, -304, 229),
    SCENE_CAMERA_ANGLE(3616, 128, 625),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-777, -288, 331),
    SCENE_CAMERA_ANGLE(720, 128, 625),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(-1149, -144, 561),
    SCENE_CAMERA_ANGLE(1616, 4064, 625),

    SCENE_AT_CUE(5, 0),
    SCENE_FOCUS_AT(-1040, -224, 470),
    SCENE_CAMERA_ANGLE(3712, 352, 625),

    SCENE_AT_CUE(6, 0),
    SCENE_FOCUS_AT(-1107, -224, 870),
    SCENE_CAMERA_ANGLE(992, 3920, 625),

    SCENE_AT_CUE(7, 0),
    SCENE_FOCUS_AT(-1758, -192, 1021),
    SCENE_CAMERA_ANGLE(3344, 3984, 625),
    SCENE_END,
};

/* 0x801019D8 */
EventStep g_saulKadaRuinsEvent41Timeline[9] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent41_DropStalactite),
    EVENT_STEP(0, 1, 90, SaulKadaRuinsEvent41_SetMapPiecesAndStartEffect),
    EVENT_STEP(0, 2, 450, SaulKadaRuinsEvent41_DoNothing),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent41_PlacePlayer),
    EVENT_STEP(0, 4, 550, SaulKadaRuinsEvent41_DoNothing2),
    EVENT_STEP(0, 5, 180, SaulKadaRuinsEvent41_PlayerSpeaksBriefly),
    EVENT_STEP(0, 6, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent41_MovePlayerAside),
    EVENT_STEP(0, 7, 420, SaulKadaRuinsEvent41_PlayerTalks),
    EVENT_END,
};

/* 0x800FD378 */
void SaulKadaRuinsEvent41_RespawnEntitiesAndFinish(EventScene *scene)
{
    int result;
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            break;
        case 1:
            result = IsCurrentStreamStopped();
            if (result != 0 && g_screenFadeDirection == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (scene->flags & EVENT_SKIPPED) {
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            }
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            SpawnStageEntities(g_saulKadaRuinsEvent41Entities, 2);
            SpawnStageEntities(g_saulKadaRuinsEvent41PaletteFades, 3);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = -0x4000000;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0x4000000;
            player->rotation.heading = 0;
            FICameraCut(); /* frame interpolation */
            g_cameraState.lookPitch = 0;
            SetMapPieceState(g_mapCells[g_mapCellCountX * (60 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (60 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (61 - g_mapCellMinZ) + (62 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (61 - g_mapCellMinZ) + (62 - g_mapCellMinX)].attribute, 1);
            PlaySoundAlways(MUSIC_SAUL_KADA_RUINS);
            FinishEventScene();
            return;
    }
}

/* 0x800FD968 */
void SaulKadaRuinsEvent41_MovePlayerAside(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->phase == 0) {
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = 0xfa800000;
        player->rotation.heading = 3072;
        scene->phase++;
    }
    if (scene->cueTime == 150) {
        AdvanceEventSceneCue(1);
        scene->phase = 0;
    }
}

/* 0x800FD878 */
void SaulKadaRuinsEvent41_PlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->phase == 0) {
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = 0xfb000000;
        player->position.components.y.value = 0;
        player->position.components.z.value = 0x3600000;
        player->rotation.heading = 3712;
        scene->phase++;
    }
    if (scene->cueTime == 245) {
        AdvanceEventSceneCue(1);
        scene->phase = 0;
    }
}

/* 0x800FD6E8 */
void SaulKadaRuinsEvent41_SetMapPiecesAndStartEffect(EventScene *scene)
{
    if (scene->cueTime == 1) {
        SetMapPieceState(g_mapCells[g_mapCellCountX * (60 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (60 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (61 - g_mapCellMinZ) + (62 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (61 - g_mapCellMinZ) + (62 - g_mapCellMinX)].attribute, 1);
        scene->entitiesData.headers[2]->state = 2;
    }
}

/* 0x800FDAB8 */
void SaulKadaRuinsEvent41_SpawnSmoke(PositionSpot *position)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = ENTITY_ACTIVE;
        model->spawnFlags |= 2;
        model->type = 3;
        model->variant = 0xf;
        model->position.components.x.parts.units = position->x;
        model->position.components.y.parts.units = position->y;
        model->position.components.z.parts.units = position->z;
        model->spawn.settings.spawnSetting = 0;
        model->spawn.settings.spawnSetting2 = 0;
        model->spawn.values.spawnValue2 = 0x46;
    }
}
