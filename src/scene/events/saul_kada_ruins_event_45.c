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
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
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
#include "saul_kada_ruins_endings.h"
#include "player_struct.h"
#include "event_scene_views.h"
#include "audio_functions.h"
#include "screen_fade_state.h"
#include "sound_names.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_state_words.h"

/* 0x801037A4 */
void SaulKadaRuinsEvent45_PlayPlayerAnimation82(EventScene *scene)
{
    if (scene->phase == 0) {
        RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
        scene->phase++;
    }
    if (scene->cueTime == 60) {
        AdvanceEventSceneCue(1);
        scene->phase = 0;
    }
}

/* 0x80103814 */
void SaulKadaRuinsEvent45_PlayerSpeaksBriefly(EventScene *scene)
{
    if (scene->cueTime == 15) {
        SetEyeAnimation(&scene->playerFace, 1, 0);
        SetMouthAnimation(&scene->playerFace, 1, 0);
    }
    if (scene->cueTime == 40) {
        SetEyeAnimation(&scene->playerFace, 0, 0);
        SetMouthAnimation(&scene->playerFace, 0, 0);
    }
}

/* 0x80103634 */
void SaulKadaRuinsEvent45_RunInAndStop(EventScene *scene)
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
            return;
        case 1:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -512);
            if (scene->cueTime != 33) {
                return;
            }
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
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

/* 0x801032D4 */
void SaulKadaRuinsEvent45_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    void *track;
    int result;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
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
                player->position.components.x.value = 0x2000000;
                player->position.components.y.value = 0xfd000000;
                player->position.components.z.value = 0xf590000;
                player->rotation.heading = 0;
                InitializeDualMotionTrack(track, g_saulKadaRuinsEvent45PlayerEyeAnimations,
                                          g_saulKadaRuinsEvent45PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                BeginEventSceneTimeline(g_saulKadaRuinsEvent45CameraScript, g_saulKadaRuinsEvent45Timeline);
                AdvanceEventSceneTimeline();
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            result = AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS);
            if (result != 0 && (g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0xd);
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(0xd);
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

/* 0x801034F8 */
void SaulKadaRuinsEvent45_RespawnEntitiesAndFinish(EventScene *scene)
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
            if (result != 0 && g_screenFadeState.direction == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (scene->flags & EVENT_SKIPPED) {
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            }
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            SpawnStageEntities(g_saulKadaRuinsEvent45Entities, 5);
            SpawnStageEntities(g_saulKadaRuinsEvent45MessageTrigger, 1);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0x2000000;
            player->position.components.y.value = 0xfd000000;
            player->position.components.z.value = 0xb000000;
            player->rotation.heading = 0;
            FinishEventScene();
            break;
    }
}

/* 0x80107C74 */
EventStep g_saulKadaRuinsEvent45Timeline[5] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent45_RunInAndStop),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent45_PlayPlayerAnimation82),
    EVENT_STEP(0, 2, 90, DoNothing),
    EVENT_STEP(0, 3, 70, SaulKadaRuinsEvent45_PlayerSpeaksBriefly),
    EVENT_END,
};

/* clang-format off */
/* 0x80107B00 */
EntitySpawn g_saulKadaRuinsEvent45Entities[5] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL   , 0x00            , 0x16, 0, 1, 0, { 0, 0, 0, 0 }      , 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 1, SPAWN_SMALL   , 0x00            , 0x1E, 0, 0, 0, { 0, 0, 0, 0 }      , 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 2, SPAWN_COMMON_UNIT, 0x00            , 0x02, 0, 0, 0, { 19, 0, 0, 0 }     , 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 3, SPAWN_UNIT    , SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 192, 112, 112, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_COMMON_UNIT, 0x00            , 0x02, 0, 0, 0, { 11, 0, 0, 0 }     , 0, 0, 0, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107B64 */
EntitySpawn g_saulKadaRuinsEvent45MessageTrigger[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_SMALL, 0x02, 0x1B, 0, 0, 0, { MESSAGE_SAUL_KADA_RUINS_C_HES_GETTING_AWAY, 0, 13, 0 }, 0, 0, 0, 0x58E },
};
/* clang-format on */
