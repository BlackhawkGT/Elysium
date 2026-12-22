#include "angles.h"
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
#include "main_video_task.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "saul_kada_ruins_scene_steps.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x80102D44 */
void SaulKadaRuinsEvent44_RespawnEntitiesAndFinish(EventScene *scene)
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
            SpawnStageEntities(g_saulKadaRuinsEvent44Entities, 5);
            SpawnStageEntities(g_saulKadaRuinsEvent44DrillBon, 1);
            SpawnStageEntities(g_saulKadaRuinsEvent44MessageTrigger, 1);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0x2000000;
            player->position.components.y.value = 0xffc00000;
            player->position.components.z.value = 0xf6000000;
            player->rotation.heading = 2048;
            FinishEventScene();
            break;
    }
}

/* 0x80103004 */
void SaulKadaRuinsEvent44_PlayPlayerAnimation92(EventScene *scene)
{
    if (scene->phase == 0) {
        RequestPlayerAnimation(0x92, 0, PLAYER_ANIMATION_RESTART);
        scene->phase++;
    }
    if (scene->cueTime == 40) {
        AdvanceEventSceneCue(1);
        scene->phase = 0;
    }
}

/* 0x800F8158 */
void RunEventTimelineFastFadeOnSkip_NoCueCheck(EventScene *scene)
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
}

/* 0x80103074 */
void SaulKadaRuinsEvent44_WalkForwardAndStop(EventScene *scene)
{
    Player *player = &g_player;
    if (player->animation == 0x96 &&
        ((signed char)player->animationPose == 4 || (signed char)player->animationPose == 22)) {
        PlaySoundAtPlayer(SOUND_PLAYER_STEP);
    }
    if (player->animation == 0x83 &&
        ((signed char)player->animationPose == 4 || (signed char)player->animationPose == 16)) {
        PlaySoundAtPlayer(SOUND_PLAYER_STEP);
    }
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(0x96, 0, PLAYER_ANIMATION_RESTART);
            scene->phase++;
            break;
        case 1:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -80);
            if (scene->cueTime == 64) {
                RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 90) {
                AdvanceEventSceneCue(1);
                scene->phase = 0;
                return;
            }
            break;
    }
}

/* 0x80102E94 */
void SaulKadaRuinsEvent44_RunInAndStop(EventScene *scene)
{
    Player *player = &g_player;
    if (player->animation == 0x95 &&
        (*(signed char *)&player->animationPose == 2 || *(signed char *)&player->animationPose == 13 ||
         *(signed char *)&player->animationPose == 22)) {
        PlaySoundAtPlayer(SOUND_PLAYER_RUNNING_STEP);
    }
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
            scene->phase++;
            return;
        case 1:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -512);
            if (scene->cueTime != 33) {
                return;
            }
            RequestPlayerAnimation(0x95, 0, PLAYER_ANIMATION_RESTART);
            scene->phase++;
            return;
        case 2:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -512);
            if (*(signed char *)&player->animationPose == 3) {
                scene->phase++;
                return;
            }
            break;
        case 3:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -118);
            if (*(signed char *)&player->animationPose == 17) {
                scene->phase++;
                return;
            }
            break;
        case 4:
            if (scene->cueTime == 70) {
                AdvanceEventSceneCue(1);
                scene->phase = 0;
            }
    }
}

/* 0x80103220 */
void SaulKadaRuinsEvent44_StopRisingSpriteStream(EventScene *scene)
{
    Unit *unit;
    switch (scene->phase) {
        case 0:
            if (scene->cueTime == 60) {
                scene->phase++;
            }
            break;
        case 1:
            unit = scene->entitiesData.units[6];
            unit->spawn.values.spawnValue--;
            if (unit->spawn.values.spawnValue < 1) {
                unit->state = 2;
                scene->phase++;
                return;
            }
            break;
    }
}

/* 0x80102B74 */
void SaulKadaRuinsEvent44_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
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
                player->position.components.x.value = 0x2000000;
                player->position.components.y.value = 0xffc00000;
                player->position.components.z.value = 0xf1770000;
                player->rotation.heading = 2048;
                BeginEventSceneTimeline(g_saulKadaRuinsEvent44CameraScript, g_saulKadaRuinsEvent44Timeline);
                AdvanceEventSceneTimeline();
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0x13);
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(0x13);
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

/* 0x8010306C */
void SaulKadaRuinsEvent44_DoNothing(void *unused)
{
}

/* 0x80103218 */
void SaulKadaRuinsEvent44_DoNothing2(void *unused)
{
}

/* 0x801031B0 */
void SaulKadaRuinsEvent44_TurnPlayerAndWait(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->phase == 0) {
        player->rotation.heading = 2304;
        scene->phase++;
    }
    if (scene->cueTime == 92) {
        AdvanceEventSceneCue(1);
        scene->phase = 0;
    }
}

/* 0x80107AB4 */
EventStep g_saulKadaRuinsEvent44Timeline[8] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent44_RunInAndStop),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent44_PlayPlayerAnimation92),
    EVENT_STEP(0, 2, 210, SaulKadaRuinsEvent44_DoNothing),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent44_WalkForwardAndStop),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent44_TurnPlayerAndWait),
    EVENT_STEP(0, 5, 60, SaulKadaRuinsEvent44_DoNothing2),
    EVENT_STEP(0, 6, 200, SaulKadaRuinsEvent44_StopRisingSpriteStream),
    EVENT_END,
};

/* clang-format off */
/* 0x80107908 */
EntitySpawn g_saulKadaRuinsEvent44DrillBon[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_ACTOR, 0x00, 0x48, 1, 0, 0, { 0, 0, 0, 0 }, 512, -1024, 2816, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x8010791C */
EntitySpawn g_saulKadaRuinsEvent44MessageTrigger[1] = {
    { ENTITY_ACTIVE, 6, SPAWN_SMALL, 0x02, 0x1B, 0, 0, 0, { MESSAGE_SAUL_KADA_RUINS_C_BONNES_ESCAPING, 0, 13, 0 }, 0, 0, 0, 0x58D },
};
/* clang-format on */
