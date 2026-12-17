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
#include "area_transition.h"
#include "player_struct.h"
#include "saul_kada_ruins_event_46_steps.h"
#include "screen_fade_state.h"
#include "game_bin_functions.h"
#include "game_player_status.h"
#include "main_state_words.h"
#include "main_video_task.h"

/* 0x80103C28 */
void SaulKadaRuinsEvent46_WalkPlayerForward(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cueTime == 30) {
        g_sceneHeldButtons = player->forwardButton;
        return;
    }
    if (scene->cueTime == 48) {
        g_sceneHeldButtons = 0;
    }
}

/* 0x801038DC */
void SaulKadaRuinsEvent46_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            ResetSceneRuntimeState();
            ResetAllMessageBoxes(1);
            scene->phase = 1;
            scene->flags |= EVENT_SKIP_LOCKED;
            return;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0x3000000;
            player->position.components.y.value = 0xffc00000;
            player->position.components.z.value = 0xfd000000;
            player->rotation.heading = 2048;
            scene->phase = 2;
            return;
        case 2:
            PlayVoiceClip(0xe);
            BeginEventSceneTimeline(g_saulKadaRuinsEvent46CameraScript, g_saulKadaRuinsEvent46Timeline);
            AdvanceEventSceneTimeline();
            scene->phase = 3;
            return;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                scene->step = 1;
                scene->phase = 0;
                scene->flags &= ~EVENT_SKIP_LOCKED;
            }
    }
}

/* 0x80103C04 */
void SaulKadaRuinsEvent46_SignalDrillBon(EventScene *scene)
{
    if (scene->cueTime == 40) {
        scene->entitiesData.bodies[0]->spawn.settings.spawnSetting = 1;
    }
}

/* 0x80103C64 */
void SaulKadaRuinsEvent46_Wait(EventScene *scene)
{
    if (scene->cueTime == 150) {
        AdvanceEventSceneCue(1);
    }
}

/* 0x800FCC08 */
void RunEventTimelineDimOnSkip(EventScene *scene)
{
    void (*cueFunction)(void *scene);
    /* 0xFF ends the timeline. */
    if (scene->timeline->part != 0xff) {
        cueFunction = scene->timeline->run;
        if (cueFunction != 0) {
            (*cueFunction)(scene);
        }
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
}

/* 0x80103AA0 */
void SaulKadaRuinsEvent46_SpawnKeyAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            break;
        case 1:
            if (g_screenFadeDirection == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (scene->flags & EVENT_SKIPPED) {
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            }
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            SpawnEventEntity(g_saulKadaRuinsEvent46MotherZoneKey);
            SpawnEventEntity(&g_saulKadaRuinsEvent46Entities[0]);
            SpawnEventEntity(&g_saulKadaRuinsEvent46Entities[1]);
            SpawnEventEntity(&g_saulKadaRuinsEvent46Entities[2]);
            SpawnEventEntity(&g_saulKadaRuinsEvent46Entities[3]);
            SpawnEventEntity(g_saulKadaRuinsEvent46MessageTrigger);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0x3000000;
            player->position.components.y.value = 0xffc00000;
            player->position.components.z.value = 0xff200000;
            player->rotation.heading = 2048;
            AdjustUpgradeCostMeter(1500);
            FinishEventScene();
            break;
    }
}

/* 0x80107E44 */
EventStep g_saulKadaRuinsEvent46Timeline[5] = {
    EVENT_STEP(0, 0, 80, 0),
    EVENT_STEP(0, 1, 90, SaulKadaRuinsEvent46_SignalDrillBon),
    EVENT_STEP(0, 2, 50, SaulKadaRuinsEvent46_WalkPlayerForward),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent46_Wait),
    EVENT_END,
};
