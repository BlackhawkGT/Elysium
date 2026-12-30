#include "angles.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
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
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "save_state_views.h"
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

/* 0x800FC604 */
void SaulKadaRuinsEvent2E_AskToHelpTron(EventScene *scene)
{
    int result;
    int *waitTimer = &scene->actorTimeData.actor.actorTime;
    switch (scene->phase) {
        case 0:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(4);
                scene->phase++;
                return;
            }
            break;
        case 1:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(4);
                scene->phase++;
                return;
            }
            break;
        case 2:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                *waitTimer = 0;
                scene->phase++;
                return;
            }
            break;
        case 3:
            if (++*waitTimer > 330) {
                BeginDialogueAtPosition(0, 0, 1, 0, MESSAGE_SAUL_KADA_RUINS_B_HELP_TRON_ASK);
                scene->phase++;
                return;
            }
            break;
        case 4:
            if (g_dialogueEvent.active == 0) {
                result = IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_HELPING_TRON);
                if (result != 0) {
                    SetMapPieceState(
                        g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
                    SetGameFlag(FLAG_DOOR_DISABLED(9));
                }
                AdvanceEventSceneCue(1);
                scene->phase = 0;
            }
    }
}

/* 0x800FC2C8 */
void SaulKadaRuinsEvent2E_StartAndPlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
            scene->phase = 1;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0xfc000000;
                player->position.components.y.value = 0;
                player->position.components.z.value = 0x5000000;
                player->rotation.heading = 0;
                RequestPlayerAnimation(0x50, 0, PLAYER_ANIMATION_RESTART);
                SpawnStageEntities(g_saulKadaRuinsEvent2EEntities, 4);
                BeginEventSceneTimeline(g_saulKadaRuinsEvent2ECameraScript, g_saulKadaRuinsEvent2ETimeline);
                AdvanceEventSceneTimeline();
                scene->step = 1;
                scene->phase = 0;
            }
    }
}

/* 0x800FC414 */
void SaulKadaRuinsEvent2E_SpawnEnemiesAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    uint8_t *descriptors;
    uint32_t count;
    switch (scene->phase) {
        case 0:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                BeginCurrentStreamFade(8);
            }
            StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
            scene->phase++;
            break;
        case 1:
            result = IsCurrentStreamStopped();
            if (result != 0 && g_screenFadeDirection == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                scene->phase++;
                return;
            }
            break;
        case 2:
            SpawnStageEntities(g_saulKadaRuinsEvent2EEntities, 4);
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_HELPING_TRON) != 0) {
                SpawnStageEntities(g_saulKadaRuinsEvent2EDrillBonBattleSetup, 1);
            } else {
                SpawnStageEntities(g_saulKadaRuinsEvent2EGustaffAndDrillBon, 3);
            }
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xfc000000;
            player->position.components.y.value = 0;
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_HELPING_TRON) != 0) {
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.z.value = 0x5000000;
                PlaySoundAlways(MUSIC_SAUL_KADA_ROCK_BOSS);
            } else {
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.z.value = 0xa000000;
                PlaySoundAlways(MUSIC_SAUL_KADA_RUINS);
            }
            player->rotation.heading = 0;
            StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            FICameraCut(); /* frame interpolation */
            g_playerLookPitch = 0;
            FinishEventScene();
            break;
    }
}

/* 0x800FC3C0 */
void SaulKadaRuinsEvent2E_RunTimeline(EventScene *scene)
{
    /* The timeline ends with the byte 0xff. */
    if (scene->timeline->part != 0xff) {
        scene->timeline->run(scene);
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
}

/* 0x800FC590 */
void SaulKadaRuinsEvent2E_WaitForAudioFades(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            if (scene->cueTime == 60) {
                scene->phase++;
            }
            break;
        case 1:
            if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                AdvanceEventSceneCue(1);
                scene->phase = 0;
                return;
            }
            break;
    }
}

/* 0x801013D8 */
EventStep g_saulKadaRuinsEvent2ETimeline[3] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent2E_WaitForAudioFades),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent2E_AskToHelpTron),
    EVENT_END,
};

/* clang-format off */
/* 0x801012B4 */
EntitySpawn g_saulKadaRuinsEvent2EEntities[4] = {
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00            , 0x02, 0, 0, 0, { 7, 0, 0, 0 }      , 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 1, SPAWN_UNIT    , 0x00            , 0x02, 0, 0, 0, { 12, 0, 0, 0 }     , 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 2, SPAWN_UNIT    , SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 192, 112, 112, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 3, SPAWN_SMALL   , 0x00            , 0x1A, 0, 0, 0, { 0, 0, 0, 0 }      , 0, 0, 0, 0 }, /* texture animator (ruins) */
};
/* clang-format on */

/* clang-format off */
/* 0x80101304 */
EntitySpawn g_saulKadaRuinsEvent2EDrillBonBattleSetup[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_SMALL, 0x00, 0x17, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80101318 */
EntitySpawn g_saulKadaRuinsEvent2EGustaffAndDrillBon[3] = {
    { ENTITY_ACTIVE, 5, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x3B, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -384, -1536,    0 }, /* stalactite */
    { ENTITY_ACTIVE, 6, SPAWN_ACTOR, 0x00            , 0x51, 2, 2, 0, { 0, 0, 0, 0 }, -1280, -256,     0, 3840 }, /* Hover Gustaff */
    { ENTITY_ACTIVE, 7, SPAWN_ACTOR, 0x00            , 0x48, 2, 2, 0, { 0, 0, 0, 0 },  -768, -224,     0,  256 }, /* Drill Bon */
};
/* clang-format on */
