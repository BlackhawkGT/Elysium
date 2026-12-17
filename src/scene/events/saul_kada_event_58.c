#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_functions.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "race_state.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "shop_tables.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "nino_saul_departure_scenes.h"
#include "scene_script.h"
#include "game_bin_functions.h"
#include "main_state_words.h"
#include "main_video_task.h"

/* 0x800F7714 */
void SaulKadaEvent58_RemoveEntityAndFinish(EventScene *scene)
{
    int musicState;
    switch (scene->phase) {
        case 0:
            musicState = IsCurrentStreamPlaying();
            if (musicState != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            musicState = IsCurrentStreamStopped();
            if (musicState != 0 && g_screenFadeDirection == 0) {
                RemoveActor(scene->entitiesData.entities[0]);
                ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
                ResetAllMessageBoxes(0);
                SetGameFlag(FLAG_AREA_VISITED_BASE + 0x60);
                SetMapPieceState(g_mapCells[g_mapCellCountX * (60 - g_mapCellMinZ) + (69 - g_mapCellMinX)].attribute,
                                 0);
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                RestoreSceneControlLock();
                g_playerFlags |= ENTITY_VISIBLE;
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
            }
    }
}

/* 0x800F73E8 */
void SaulKadaEvent58_StartLanding(EventScene *scene)
{
    Actor *entity;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            g_player.flags &= ~ENTITY_VISIBLE;
            entity = g_stageEntities.actor;
            scene->entitiesData.entities[0] = g_stageEntities.bytes;
            scene->actorTimeData.data.landing.landingY = entity->position.components.y.parts.units;
            entity->position.components.y.parts.units -= 1024;
            entity->velocity.y = 256;
            entity->acceleration.y = -16;
            entity->spawn.settings.spawnSetting = 1;
            entity->spawn.settings.spawnSetting2 = 0;
            scene->phase++;
        case 1:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0xf);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(0xf);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                BeginEventSceneTimeline(g_saulKadaEvent58CameraScript, g_saulKadaEvent58Timeline);
                AdvanceEventSceneTimeline();
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800F754C */
void SaulKadaEvent58_LowerEntityToLanding(EventScene *scene)
{
    Actor *entity;
    entity = scene->entitiesData.actors[0];
    switch (scene->phase) {
        case 0:
            if (entity->phase == 0 &&
                entity->position.components.y.parts.units >= scene->actorTimeData.data.landing.landingY - 512) {
                entity->spawn.settings.spawnSetting2 = 0x40;
                entity->phase++;
            }
            if (entity->position.components.y.parts.units >= scene->actorTimeData.data.landing.landingY - 256) {
                scene->phase++;
            }
            break;
        case 1:
            entity->velocity.y += entity->acceleration.y;
            if (entity->velocity.y <= 32) {
                entity->velocity.y = 32;
                entity->acceleration.y = 0;
                scene->phase++;
            }
            break;
        case 2:
            if (entity->position.components.y.parts.units >= scene->actorTimeData.data.landing.landingY) {
                entity->position.components.y.parts.units = scene->actorTimeData.data.landing.landingY;
                entity->velocity.y = 0;
                entity->acceleration.y = 0;
                scene->phase++;
            }
            break;
        case 3:
            if (scene->counter == 30) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->phase++;
            } else {
                scene->counter++;
            }
            break;
        case 4:
            if (g_screenFadeDirection == 0) {
                EVENT_START_STEP(scene, 2);
            }
    }
    MoveEntityLocal(entity, 0, entity->velocity.y, 0);
    if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
        StartScreenFade(FADE_DIM_TO_BLACK, 0);
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
}

/* clang-format off */
/* 0x800FB8B0 */
SceneWord g_saulKadaEvent58CameraScript[11] = {
    SCENE_AT_FRAME(0),
    SCENE_CAMERA_PLACED,
    SCENE_FOCUS_ON_ENTITY(0, 256, 512, 256),
    SCENE_CAMERA_AT(5600, -960, 2048),
    SCENE_END,
};
/* clang-format on */

/* JP 0x800FB8DC; US 0x800FBE5C */
EventStep g_saulKadaEvent58Timeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, 0),
    EVENT_END,
};
