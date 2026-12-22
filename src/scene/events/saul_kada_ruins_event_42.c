#include "angles.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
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

/* 0x80101A78 */
void SaulKadaRuinsEvent42_StartAndPlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t *track;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
            scene->phase = 1;
            scene->flags |= EVENT_SKIP_LOCKED;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                track = (uint8_t *)&scene->playerFace;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0xf9270000;
                player->position.components.y.value = 0x100000;
                player->position.components.z.value = 0x2000000;
                player->rotation.heading = 3072;
                InitializeDualMotionTrack(track, g_saulKadaRuinsEvent42PlayerEyeAnimations,
                                          g_saulKadaRuinsEvent42PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                BeginEventSceneTimeline(g_saulKadaRuinsEvent42CameraScript, g_saulKadaRuinsEvent42Timeline);
                AdvanceEventSceneTimeline();
                scene->step = 1;
                scene->phase = 0;
                scene->cuePhase = 0;
            }
    }
}

/* 0x80101D88 */
void SaulKadaRuinsEvent42_RunInAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    if (player->animation == 0x95 &&
        (*(signed char *)&player->animationPose == 2 || *(signed char *)&player->animationPose == 13 ||
         *(signed char *)&player->animationPose == 22)) {
        PlaySoundAtPlayer(SOUND_PLAYER_RUNNING_STEP);
    }
    switch (scene->cuePhase) {
        case 0:
            result = AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS);
            if (result != 0) {
                QueueDiscFile(0xc9);
                scene->cuePhase++;
            }
            break;
        case 1:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && g_drawBufferIndex == 1) {
                scene->cuePhase++;
            }
            break;
        case 2:
            break;
    }
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
            scene->phase++;
            return;
        case 1:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -512);
            if (scene->cueTime != 17) {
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
            if (scene->cueTime == 80) {
                scene->phase++;
                return;
            }
            break;
        case 5:
            if (scene->cuePhase == 2) {
                QueueVoiceClipSeek(5);
                scene->phase++;
                return;
            }
            break;
        case 6:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(5);
                scene->phase++;
                return;
            }
            break;
        case 7:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                scene->flags &= ~EVENT_SKIP_LOCKED;
                AdvanceEventSceneCue(1);
                scene->phase = 0;
                scene->cuePhase = 0;
            }
    }
}

/* 0x80101C38 */
void SaulKadaRuinsEvent42_SpawnHoverGustaffAndFinish(EventScene *scene)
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
            SpawnStageEntities(g_saulKadaRuinsEvent42HoverGustaff, 1);
            SpawnStageEntities(g_saulKadaRuinsEvent42Entities, 2);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xfb000000;
            player->position.components.y.value = 0x100000;
            player->position.components.z.value = 0x2000000;
            player->rotation.heading = 3072;
            player->holdAnimation = 0;
            PlaySoundAlways(MUSIC_HOVER_GUSTAFF_BATTLE);
            FinishEventScene();
            break;
    }
}

/* 0x80102010 */
void SaulKadaRuinsEvent42_DoNothing(void *unused)
{
}

/* 0x80102110 */
void SaulKadaRuinsEvent42_DoNothing2(void *unused)
{
}

/* 0x80102118 */
void SaulKadaRuinsEvent42_DoNothing3(void *unused)
{
}

/* 0x801075BC */
EventStep g_saulKadaRuinsEvent42Timeline[7] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent42_RunInAndPlayVoice),
    EVENT_STEP(0, 1, 100, SaulKadaRuinsEvent42_DoNothing),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent42_HoldPlayerAnimation82),
    EVENT_STEP(0, 3, 165, SaulKadaRuinsEvent42_PlayerSpeaksBriefly),
    EVENT_STEP(0, 4, 380, SaulKadaRuinsEvent42_DoNothing2),
    EVENT_STEP(0, 5, 170, SaulKadaRuinsEvent42_DoNothing3),
    EVENT_END,
};

/* clang-format off */
/* 0x80107448 */
EntitySpawn g_saulKadaRuinsEvent42Entities[2] = {
    { ENTITY_ACTIVE, 3, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_SMALL   , 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107470 */
EntitySpawn g_saulKadaRuinsEvent42HoverGustaff[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x51, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -320, 512, 1024 }, /* Hover Gustaff */
};
/* clang-format on */
