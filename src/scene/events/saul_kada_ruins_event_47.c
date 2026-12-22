#include "angles.h"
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
#include "main_resource_update_values.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "message_ids.h"
#include "mine_saul_scene_entries.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "screen_fade_state.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "message_functions.h"


/* 0x80104118 */
void SaulKadaRuinsEvent47_PlayPlayerAnimation50(EventScene *scene)
{
    if (scene->phase == 0) {
        RequestPlayerAnimation(0x50, 0, PLAYER_ANIMATION_RESTART);
        scene->phase++;
    }
    if (scene->cueTime == 90) {
        AdvanceEventSceneCue(1);
        scene->phase = 0;
    }
}

/* 0x80103F24 */
void SaulKadaRuinsEvent47_RespawnEntitiesAndFinish(EventScene *scene)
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
            SpawnStageEntities(g_saulKadaRuinsEvent47KeyMover, 1);
            SpawnStageEntities(g_saulKadaRuinsEvent47Entities, 4);
            SpawnStageEntities(g_saulKadaRuinsEvent47MessageTrigger, 1);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0x3000000;
            player->position.components.y.value = 0xffc00000;
            player->position.components.z.value = 0xfb000000;
            player->rotation.heading = 0;
            FadeAudioChannelsToLevel(4, 819, 0, 0);
            FICameraCut(); /* frame interpolation */
            g_playerLookPitch = 0;
            FinishEventScene();
            break;
    }
}

/* 0x80103CD0 */
void SaulKadaRuinsEvent47_StartAndSpawnEntities(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
            ResetAllMessageBoxes(1);
            scene->phase = 1;
            scene->flags |= EVENT_SKIP_LOCKED;
            return;
        case 1:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeDirection == 0) {
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                player->eyeFrame = 0;
                player->mouthFrame = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0x3000000;
                player->position.components.y.value = 0xffc00000;
                player->position.components.z.value = 0xfb000000;
                player->rotation.heading = 0;
                SpawnEventEntity(&g_saulKadaRuinsEvent47Entities[0]);
                SpawnEventEntity(&g_saulKadaRuinsEvent47Entities[1]);
                SpawnEventEntity(&g_saulKadaRuinsEvent47Entities[2]);
                SpawnEventEntity(&g_saulKadaRuinsEvent47Entities[3]);
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0x12);
                scene->phase = 4;
                return;
            }
            break;
        case 4:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(0x12);
                scene->phase = 5;
                return;
            }
            break;
        case 5:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                BeginEventSceneTimeline(g_saulKadaRuinsEvent47CameraScript, g_saulKadaRuinsEvent47Timeline);
                AdvanceEventSceneTimeline();
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                scene->step = 1;
                scene->phase = 0;
            }
    }
}

/* 0x80104100 */
void SaulKadaRuinsEvent47_DoNothing(void *unused)
{
}

/* 0x80104108 */
void SaulKadaRuinsEvent47_DoNothing2(void *unused)
{
}

/* 0x80104110 */
void SaulKadaRuinsEvent47_DoNothing3(void *unused)
{
}

/* 0x80104180 */
void SaulKadaRuinsEvent47_DoNothing4(void *unused)
{
}

/* 0x80108008 */
EventStep g_saulKadaRuinsEvent47Timeline[7] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent47_AllowSkipAfterFadeIn),
    EVENT_STEP(0, 1, 30, SaulKadaRuinsEvent47_DoNothing),
    EVENT_STEP(0, 2, 60, SaulKadaRuinsEvent47_DoNothing2),
    EVENT_STEP(0, 3, 120, SaulKadaRuinsEvent47_DoNothing3),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent47_PlayPlayerAnimation50),
    EVENT_STEP(0, 5, 210, SaulKadaRuinsEvent47_DoNothing4),
    EVENT_END,
};

/* clang-format off */
/* 0x80107EA0 */
EntitySpawn g_saulKadaRuinsEvent47Entities[4] = {
    { ENTITY_ACTIVE, 1, SPAWN_SMALL   , 0x00            , 0x16, 0, 1, 0, { 0, 0, 0, 0 }      , 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 2, SPAWN_COMMON_UNIT, 0x00            , 0x02, 0, 0, 0, { 11, 0, 0, 0 }     , 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 3, SPAWN_UNIT    , SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 192, 112, 112, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_SMALL   , 0x00            , 0x15, 0, 0, 0, { 0, 0, 0, 0 }      , 0, 0, 0, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107E8C */
EntitySpawn g_saulKadaRuinsEvent47KeyMover[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x1F, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107EF0 */
EntitySpawn g_saulKadaRuinsEvent47MessageTrigger[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_SMALL, 0x02, 0x1B, 0, 7, 0, { MESSAGE_SAUL_KADA_RUINS_C_THIRD_KEY_FOUND, 0, 13, 0 }, 86, -1, -1, 0x590 },
};
/* clang-format on */

/* 0x8010408C */
void SaulKadaRuinsEvent47_AllowSkipAfterFadeIn(EventScene *scene)
{
    if (scene->phase == 0 && g_screenFadeDirection == 0) {
        scene->flags &= ~EVENT_SKIP_LOCKED;
        scene->phase++;
    }
    if (scene->cueTime == 85) {
        AdvanceEventSceneCue(1);
        scene->phase = 0;
    }
}
