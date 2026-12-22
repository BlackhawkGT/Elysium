#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "effects_small.h"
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
#include "main_functions.h"
#include "main_state_words.h"
#include "main_tables.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "model_animation.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_control.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "sulphur_deck_scene_steps.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x80100FB4 */
void RunEventTimelineDimOnSkip_EndAtPhase1(EventScene *scene)
{
    void (*cueFunction)(void *scene);
    if (scene->timeline->part != 0xff) {
        cueFunction = scene->timeline->run;
        if (cueFunction != 0) {
            cueFunction(scene);
        }
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            scene->step = 2;
            scene->phase = 0;
            AdvanceEventSceneTimeline();
            return;
        }
    } else {
        scene->step = 2;
        scene->phase = 1;
    }
    AdvanceEventSceneTimeline();
}

/* 0x800F73B4 */
void SulphurBottomDeckEvent5A_FixRandomSeedAndStart(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            StartScreenFade(FADE_OUT_TO_BLACK, 0);
            scene->flags |= EVENT_SKIP_LOCKED;
            ResetSceneViewState();
            scene->phase++;
            return;
        case 1:
            if (g_screenFadeDirection == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetMessageBox(4, 1);
            BeginEventSceneTimeline(g_sulphurBottomDeckEvent5ACameraScript, g_sulphurBottomDeckEvent5ATimeline);
            NEXT_RANDOM2();
            scene->actorTimeData.data.seed.savedSeed = g_randomSeed;
            /* A fixed seed makes the scene play the same every time. */
            g_randomSeed = 0x873ca9e6;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            player->eyeFrame = 0;
            player->mouthFrame = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = WORLD_UNITS(-512);
            player->position.components.z.value = WORLD_UNITS(-2048);
            player->rotation.heading = ANGLE_180;
            EVENT_RESET_CUE_PHASES(scene);
            scene->phase++;
        case 3:
            if (TryEnterPlayerEventState() == 0) {
                EVENT_START_STEP(scene, 1);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            }
    }
}

/* 0x800F75D8 */
void SulphurBottomDeckEvent5A_SpawnGeetzAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            break;
        case 1:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeDirection == 0) {
                if ((scene->flags & EVENT_SKIPPED) != 0) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                }
                scene->phase++;
            }
            break;
        case 2:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            SpawnStageEntities(g_sulphurBottomDeckEvent5AGeetz, 1);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = WORLD_UNITS(-512);
            player->position.components.z.value = WORLD_UNITS(-2048);
            player->rotation.heading = ANGLE_180;
            g_randomSeed = NEXT_RANDOM_SEED2(scene->actorTimeData.data.seed.savedSeed);
            FinishEventScene();
            g_sceneCamera.roll = 0;
            break;
    }
}

/* JP 0x800FAC50; US 0x800FACC4 */
EventStep g_sulphurBottomDeckEvent5ATimeline[6] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent5A_FadeInAndStartVoice),
    EVENT_STEP(0, 1, 150, SulphurBottomDeckEvent5A_DoNothing),
    EVENT_STEP(0, 2, 60, SulphurBottomDeckEvent5A_DoNothing2),
    EVENT_STEP(0, 3, 150, SulphurBottomDeckEvent5A_DoNothing3),
    EVENT_STEP(0, 4, 90, SulphurBottomDeckEvent5A_TiltCamera),
    EVENT_END,
};

/* clang-format off */
/* 0x800FAB54 */
EntitySpawn g_sulphurBottomDeckEvent5AGeetz[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x3F, 1, 1, 1, { 0, 0, 0, 0 }, 0, -1024, 2048, 2048 }, /* Geetz */
};
/* clang-format on */

/* 0x800F773C */
void SulphurBottomDeckEvent5A_FadeInAndStartVoice(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation(0x8b, 0, PLAYER_ANIMATION_RESTART);
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            QueueVoiceClipSeek(0x1b);
            scene->cuePhase++;
            return;
        case 1:
            if (g_screenFadeDirection == 0) {
                QueueDiscVoiceClip(0x1b);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if (IsCurrentStreamPlaying() != 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                scene->cueSubPhase = 15;
                return;
            }
            break;
        case 3:
            scene->cueSubPhase--;
            if (scene->cueSubPhase == 0) {
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F7864 */
void SulphurBottomDeckEvent5A_TiltCamera(EventScene *scene)
{
    if (scene->cueTime == 0) {
        FICameraCut(); /* frame interpolation */
        g_sceneCameraRoll = -48;
    }
}
