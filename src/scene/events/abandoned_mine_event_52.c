#include "abandoned_mine_scene_steps.h"
#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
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
#include "game_player_status.h"
#include "item_ids.h"
#include "items.h"
#include "long_vector_views.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "sound_names.h"
#include "staff_roll.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_shared_values.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800FE8EC */
void AbandonedMineEvent52_WalkInAndSwapModels(EventScene *scene)
{
    Player *player = &g_player;
    int fadesDone;
    switch (scene->cueTime) {
        case 1:
            scene->actorTimeData.data.abandonedMine52.modelSwapPending = 0;
            g_sceneHeldButtons = PLAYER_DATA(player)->buttonMap.buttons[0];
            break;
        case 50:
            g_sceneHeldButtons = 0;
            break;
        case 80:
            scene->actorTimeData.data.abandonedMine52.modelSwapPending = 1;
            break;
    }
    if (scene->actorTimeData.data.abandonedMine52.modelSwapPending != 0) {
        fadesDone = AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS);
        if (fadesDone != 0 && (g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && g_drawBufferIndex == 1) {
            g_modelBufferIndex ^= 1;
            SelectActorRenderBuffer();
            PlaySoundAlways(MUSIC_ABANDONED_MINE_BOSS);
            AdvanceEventSceneCue(1);
        }
    }
}

/* 0x800FE664 */
void AbandonedMineEvent52_StartAndLoadSceneData(EventScene *scene)
{
    Player *player = &g_player;
    int playerBusy;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
            BeginEventSceneTimeline(g_abandonedMineEvent52Commands, g_abandonedMineEvent52Timeline);
            AdvanceEventSceneTimeline();
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            scene->phase++;
        case 1:
            playerBusy = TryEnterPlayerEventState();
            if (playerBusy == 0) {
                ReleasePlayerFromEvent();
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0xf5000000;
                player->position.components.y.value = 0xffff0000;
                player->position.components.z.value = 0x400000;
                player->rotation.heading = ANGLE_270;
                player->previousTurnQuarter = 0;
                player->turnQuarter = 0;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                player->eyeFrame = 0;
                player->mouthFrame = 0;
                QueueDiscFile(0x67);
                g_sceneHeldButtons = 0;
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x8010189C (US 0x801018C4) */
EventStep g_abandonedMineEvent52Timeline[3] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, AbandonedMineEvent52_WalkInAndSwapModels),
    EVENT_STEP(0, 1, 120, DoNothing),
    EVENT_END,
};

/* 0x800FE7E0 */
void AbandonedMineEvent52_SaveOpponentAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            scene->phase++;
        case 1:
            if (g_screenFadeDirection == 0) {
                if ((scene->flags & EVENT_SKIPPED) != 0) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                }
                scene->phase++;
            }
            break;
        case 2:
            g_stageSharedValues.abandonedMine.area12Opponent = scene->entitiesData.entities[0];
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xfb200000;
            player->position.components.y.value = 0xffff0000;
            player->position.components.z.value = 0x400000;
            player->rotation.heading = ANGLE_270;
            player->airborne = 0;
            g_minimapRuntimeState.flags.bytes.flags &= ~MINIMAP_SHOWN;
            SetPendingDiscFileSeek(0x66);
            FinishEventScene();
            break;
    }
}
