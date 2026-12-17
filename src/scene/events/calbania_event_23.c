#include "angles.h"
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
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "calbania_city_scene_tables.h"
#include "screen_fade_state.h"
#include "runtime_startup.h"
#include "player_struct.h"
#include "player_views.h"
#include "event_scene_views.h"
#include "scene_functions.h"
#include "player_functions.h"
#include "audio_functions.h"
#include "game_bin_functions.h"
#include "game_player_status.h"
#include "main_state_words.h"
#include "main_tables.h"
#include "main_video_task.h"

/* 0x800F894C */
void CalbaniaEvent23_PlacePlayerAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    int streamStatus;
    switch (scene->phase) {
        case 0:
            streamStatus = IsCurrentStreamPlaying();
            if (streamStatus != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            break;
        case 1:
            streamStatus = IsCurrentStreamStopped();
            if (streamStatus != 0 && g_screenFadeDirection == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((scene->flags & EVENT_SKIPPED) != 0) {
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            }
            ControlEntityPools(0xefe, POOLS_REMOVE);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xfe700000;
            player->position.components.y.value = 0xfeff0000;
            player->position.components.z.value = 0xfd700000;
            player->rotation.heading = 2560;
            FinishEventScene();
            return;
    }
}

/* 0x800F8A68 */
void CalbaniaEvent23_SignalShuAndBirdbots(EventScene *scene)
{
    switch (scene->cueTime) {
        case 5:
            scene->entitiesData.headers[3]->spawn.settings.spawnSetting = 1;
            return;
        case 25:
            scene->entitiesData.headers[3]->spawn.settings.spawnSetting = 2;
            return;
        case 30:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 1;
            scene->entitiesData.headers[2]->spawn.settings.spawnSetting = 1;
            return;
        case 35:
            scene->entitiesData.headers[1]->spawn.settings.spawnSetting = 1;
            return;
        case 55:
            scene->entitiesData.headers[2]->spawn.settings.spawnSetting = 2;
    }
}

/* 0x800F8AF0 */
void CalbaniaEvent23_SkatePlayerUntilAirborne(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            scene->entitiesData.headers[3]->spawn.settings.spawnSetting = 3;
            break;
        case 15:
            scene->cuePhase = 1;
            break;
    }
    if (scene->cuePhase != 0) {
        g_eventController.held = (uint16_t)player->forwardButton | (uint16_t)player->skateButton;
        if ((signed char)player->airborne != 0) {
            scene->cuePhase = 0;
            g_eventController.held = 0;
            g_eventController.pressed = 0;
        }
    }
}

/* 0x800F8780 */
void CalbaniaEvent23_FadeInAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t flags;
    int streamStatus;
    switch (scene->phase) {
        case 0:
            scene->phase = 1;
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            scene->flags |= EVENT_SKIP_LOCKED;
            ResetSceneViewState();
        case 1:
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xfe200000;
            player->position.components.y.value = 0xfce00000;
            player->position.components.z.value = 0xfd200000;
            player->rotation.heading = 2560;
            BeginEventSceneTimeline(g_calbaniaEvent23Commands, g_calbaniaEvent23Timeline);
            AdvanceEventSceneTimeline();
            scene->phase++;
            return;
        case 2:
            PlayVoiceClip(0xb);
            scene->phase++;
            return;
        case 3:
            streamStatus = IsCurrentStreamPlaying();
            if (streamStatus != 0 && g_screenFadeState.direction == 0) {
                flags = scene->flags;
                EVENT_START_STEP(scene, 1);
                scene->flags = flags & ~EVENT_SKIP_LOCKED;
            }
        default:
            return;
    }
}

/* 0x800FA838 */
EventStep g_calbaniaEvent23Timeline[3] = {
    EVENT_STEP(0, 0, 130, CalbaniaEvent23_SignalShuAndBirdbots),
    EVENT_STEP(0, 1, 100, CalbaniaEvent23_SkatePlayerUntilAirborne),
    EVENT_END,
};
