#include "angles.h"
#include "area_transition.h"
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
#include "gameplay_state.h"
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
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "saul_kada_ruins_event_40_steps.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "title_screen.h"
#include "units.h"
#include "weapon_development_weapon_list.h"
#include "world_units.h"

/* 0x800FCD4C */
void SaulKadaRuinsEvent40_PlayerTalks(EventScene *scene)
{
    switch (scene->cueTime) {
        case 110:
            SetMouthAnimation(&scene->playerFace, 1, 0);
            break;
        case 190:
            SetMouthAnimation(&scene->playerFace, 0, 0);
            return;
        case 200:
            AdvanceEventSceneCue(1);
            return;
    }
}

/* 0x800FCFEC */
void SaulKadaRuinsEvent40_ChangePlayerMouth(EventScene *scene)
{
    switch (scene->cueTime) {
        case 270:
            SetMouthAnimation(&scene->playerFace, 3, 0);
            break;
        case 307:
            SetMouthAnimation(&scene->playerFace, 2, 0);
            break;
    }
}

/* 0x800FD044 */
void SaulKadaRuinsEvent40_SpawnSmoke(int16_t *position)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = ENTITY_ACTIVE;
        model->type = 3;
        model->variant = 0x17;
        model->position.components.x.parts.units = position[0];
        model->position.components.y.parts.units = position[1];
        model->position.components.z.parts.units = position[2];
        model->spawn.settings.spawnSetting = 0;
        model->spawn.settings.spawnSetting2 = 0;
        model->spawn.values.spawnValue2 = 0x3c;
    }
}

/* 0x800FC9B8 */
void SaulKadaRuinsEvent40_RunSkippableTimeline(EventScene *scene)
{
    if (scene->timeline->part != 0xff) {
        scene->timeline->run(scene);
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
    AdvanceMotionTrack(&scene->playerFace);
}

/* 0x800FCB88 */
void SaulKadaRuinsEvent40_RunPlayerIn(EventScene *scene)
{
    Player *player = &g_player;
    if (player->animation == 0x81 &&
        (*(signed char *)&player->animationPose == 2 || *(signed char *)&player->animationPose == 13 ||
         *(signed char *)&player->animationPose == 22)) {
        PlaySoundAtPlayer(SOUND_PLAYER_RUNNING_STEP);
    }
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
            scene->phase++;
            break;
        case 1:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -512);
            if (scene->cueTime == 49) {
                RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
            }
            break;
        case 2:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -512);
            if (*(signed char *)&player->animationPose == 3) {
                scene->phase++;
            }
            break;
        case 3:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -118);
            if (*(signed char *)&player->animationPose == 17) {
                scene->phase++;
            }
            break;
        case 4:
            if (scene->cuePhase == 0 && (*(signed char *)&player->animationStatus & ANIMATION_FINISHED) != 0) {
                RequestPlayerAnimation(0x50, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
            }
            if (scene->cueTime == 120) {
                AdvanceEventSceneCue(1);
                scene->phase = 0;
                scene->cuePhase = 0;
            }
            break;
    }
}

/* 0x800FCF00 */
void SaulKadaRuinsEvent40_PlayerStepsBack(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            if (scene->cueTime == 110) {
                RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
            }
            break;
        case 1:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, 21);
            if ((signed char)player->animationPose == 24) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (((signed char)player->animationStatus & ANIMATION_FINISHED) != 0) {
                RequestPlayerAnimation(0x50, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
                return;
            }
            break;
    }
}

/* 0x800FCDD4 */
void SaulKadaRuinsEvent40_SpawnTwoSmokes(EventScene *scene)
{
    int16_t spawnPoint[4];
    if (scene->cueTime == 20) {
        spawnPoint[0] = -1312;
        spawnPoint[1] = -384;
        spawnPoint[2] = 32;
        SaulKadaRuinsEvent40_SpawnSmoke(spawnPoint);
        spawnPoint[0] = -1248;
        spawnPoint[1] = -384;
        spawnPoint[2] = 32;
        SaulKadaRuinsEvent40_SpawnSmoke(spawnPoint);
    }
}

/* 0x800FCE3C */
void SaulKadaRuinsEvent40_PlayerTalksAndReacts(EventScene *scene)
{
    switch (scene->cueTime) {
        case 120:
            SetMouthAnimation(&scene->playerFace, 1, 0);
            return;
        case 180:
            SetEyeAnimation(&scene->playerFace, 1, 0);
            return;
        case 257:
            SetMouthAnimation(&scene->playerFace, 0, 0);
            return;
        case 270:
            SetEyeAnimation(&scene->playerFace, 2, 0);
            SetMouthAnimation(&scene->playerFace, 2, 0);
            AdvanceEventSceneCue(1);
    }
}

/* 0x800FC7D4 */
void SaulKadaRuinsEvent40_StartAndSpawnStalactites(EventScene *scene)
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
                track = &scene->playerFace;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0xfc000000;
                player->position.components.y.value = 0;
                player->position.components.z.value = 0xad90000;
                player->rotation.heading = 0;
                InitializeDualMotionTrack(track, g_saulKadaRuinsEvent40PlayerEyeAnimations,
                                          g_saulKadaRuinsEvent40PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                BeginEventSceneTimeline(g_saulKadaRuinsEvent40CameraScript, g_saulKadaRuinsEvent40Timeline);
                AdvanceEventSceneTimeline();
                SpawnEventEntity(&g_saulKadaRuinsEvent40Stalactite[0]);
                SpawnEventEntity(&g_saulKadaRuinsEvent40Stalactite[1]);
                SpawnEventEntity(&g_saulKadaRuinsEvent40Stalactite[2]);
                SpawnEventEntity(g_saulKadaRuinsEvent40PaletteFade);
                SpawnStageEntities(g_saulKadaRuinsEvent40Entities, 3);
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
                QueueDiscVoiceClip(0x16);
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

/* 0x800FCA44 */
void SaulKadaRuinsEvent40_RespawnEntitiesAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    int result;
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
            SpawnStageEntities(g_saulKadaRuinsEvent40Entities, 6);
            SpawnStageEntities(g_saulKadaRuinsEvent40PaletteFades, 3);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xfc000000;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0xa000000;
            player->rotation.heading = 0;
            PlaySoundAlways(MUSIC_SAUL_KADA_RUINS);
            FinishEventScene();
            break;
    }
}

/* 0x800FCD3C */
void SaulKadaRuinsEvent40_DoNothing(void *unused)
{
}

/* 0x800FCD44 */
void SaulKadaRuinsEvent40_DoNothing2(void *unused)
{
}

/* 0x800FCDCC */
void SaulKadaRuinsEvent40_DoNothing3(void *unused)
{
}

/* 0x800FCFE4 */
void SaulKadaRuinsEvent40_DoNothing4(void *unused)
{
}

/* 0x800FD03C */
void SaulKadaRuinsEvent40_DoNothing5(void *unused)
{
}

/* 0x80101500 */
SceneWord g_saulKadaRuinsEvent40CameraScript[117] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),
    SCENE_FOCUS_AT(-1154, -144, 2155),
    SCENE_CAMERA_ANGLE(2032, 0, 656),

    SCENE_AT_CUE(0, 50),
    SCENE_FOCUS_AT(-1154, -144, 939),
    SCENE_CAMERA_ANGLE(2032, 0, 656),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(-1026, -528, 271),
    SCENE_CAMERA_ANGLE(2032, 112, 656),

    SCENE_AT_CUE(2, 0),
    SCENE_FOCUS_AT(-1074, -192, 698),
    SCENE_CAMERA_ANGLE(1952, 4032, 656),

    SCENE_AT_CUE(3, 0),
    SCENE_FOCUS_AT(-840, -144, 1374),
    SCENE_CAMERA_ANGLE(304, 4064, 656),

    SCENE_AT_CUE(4, 0),
    SCENE_FOCUS_AT(-1124, -160, 873),
    SCENE_CAMERA_ANGLE(2000, 0, 656),

    SCENE_AT_CUE(5, 0),
    SCENE_FOCUS_AT(-1248, -336, -232),
    SCENE_CAMERA_ANGLE(1968, 48, 656),

    SCENE_AT_CUE(6, 0),
    SCENE_FOCUS_AT(-882, -144, 1429),
    SCENE_CAMERA_ANGLE(208, 4064, 656),

    SCENE_AT_CUE(7, 0),
    SCENE_FOCUS_AT(-1134, -128, 984),
    SCENE_CAMERA_ANGLE(2080, 4064, 656),

    SCENE_AT_CUE(8, 0),
    SCENE_FOCUS_AT(-1405, -192, 247),
    SCENE_CAMERA_ANGLE(1664, 4048, 656),

    SCENE_AT_CUE(9, 0),
    SCENE_FOCUS_AT(-1071, -336, 344),
    SCENE_CAMERA_ANGLE(3968, 352, 656),

    SCENE_AT_CUE(10, 0),
    SCENE_FOCUS_AT(-1027, -288, 312),
    SCENE_CAMERA_ANGLE(2048, 176, 656),
    SCENE_END,
};

/* 0x801016D4 */
EventStep g_saulKadaRuinsEvent40Timeline[12] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent40_RunPlayerIn),
    EVENT_STEP(0, 1, 500, SaulKadaRuinsEvent40_DoNothing),
    EVENT_STEP(0, 2, 280, SaulKadaRuinsEvent40_DoNothing2),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent40_PlayerTalks),
    EVENT_STEP(0, 4, 200, SaulKadaRuinsEvent40_DoNothing3),
    EVENT_STEP(0, 5, 140, SaulKadaRuinsEvent40_SpawnTwoSmokes),
    EVENT_STEP(0, 6, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent40_PlayerTalksAndReacts),
    EVENT_STEP(0, 7, 200, SaulKadaRuinsEvent40_PlayerStepsBack),
    EVENT_STEP(0, 8, 240, SaulKadaRuinsEvent40_DoNothing4),
    EVENT_STEP(0, 9, 330, SaulKadaRuinsEvent40_ChangePlayerMouth),
    EVENT_STEP(0, 10, 690, SaulKadaRuinsEvent40_DoNothing5),
    EVENT_END,
};

/* clang-format off */
/* 0x801014C4 */
EntitySpawn g_saulKadaRuinsEvent40PaletteFades[3] = {
    { ENTITY_ACTIVE, 6, SPAWN_UNIT, 0x00, 0x02, 0, 0, 0, { 14, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 7, SPAWN_UNIT, 0x00, 0x02, 0, 0, 0, { 15, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 8, SPAWN_UNIT, 0x00, 0x02, 0, 0, 0, { 16, 0, 0, 0 }, 0, 0, 0, 0 },
};
/* clang-format on */
