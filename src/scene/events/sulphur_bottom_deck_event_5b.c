#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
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
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_control.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "sulphur_deck_scene_steps.h"
#include "units.h"
#include "world_units.h"

/* 0x800F7D5C */
void SulphurBottomDeckEvent5B_PlayPlayerAnimations(EventScene *scene)
{
    if (scene->cueTime == 0) {
        RequestPlayerAnimation(0x8b, 0, PLAYER_ANIMATION_RESTART);
    }
    if (scene->cueTime == 150) {
        RequestPlayerAnimation(0x8e, 0, PLAYER_ANIMATION_RESTART);
    }
}

/* 0x800F7ED4 */
void SulphurBottomDeckEvent5B_SpawnExplosion(void)
{
    Model *model;
    model = CreateCommonModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 7;
        model->variant = 0x21;
        model->spawnFlags |= 2;
        model->position.components.x.parts.units = 0;
        model->position.components.y.parts.units = 3984;
        model->position.components.z.parts.units = 0;
        model->spawn.values.spawnValue = 0x100;
        model->spawn.values.spawnValue2 = 0;
    }
}

/* 0x800F7DB4 */
void SulphurBottomDeckEvent5B_ExplodeAndWhiteOut(EventScene *scene)
{
    if ((int)scene->cueTime >= 15 && (scene->cueTime & 7) != 0) {
        SulphurBottomDeckEvent5B_SpawnExplosion();
    }
    switch (scene->phase) {
        case 0:
            if (scene->cueTime == 30) {
                PlaySoundPanned(SOUND_LARGE_EXPLOSION, 0, 96);
                scene->flags |= EVENT_SKIP_LOCKED;
                StartScreenFade(FADE_OUT_TO_WHITE_SLOWER, 0);
                scene->phase++;
                return;
            }
            break;
        case 1:
            if (g_screenFadeDirection == 0) {
                EmitSolidColorPrimitive();
                scene->phase++;
                return;
            }
            break;
        case 2:
            EmitSolidColorPrimitive();
            if (g_screenFadeDirection == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK_SLOWER, 0);
                scene->phase++;
                return;
            }
            break;
        case 3:
            EmitSolidColorPrimitive();
    }
}

/* 0x800F7AD8 */
void SulphurBottomDeckEvent5B_RestoreRandomSeedAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            return;
        case 1:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeDirection == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            scene->phase++;
            transition->state = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x52;
            transition->area = 0;
            transition->fadeOut = 0xff;
            ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS,
                               POOLS_REMOVE);
            return;
        case 3:
            if (transition->state == 0) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player->flags |= ENTITY_VISIBLE;
                g_randomSeed = NEXT_RANDOM_SEED2(scene->actorTimeData.data.seed.savedSeed);
                FinishEventScene();
            }
    }
}

/* 0x800F78C0 */
void SulphurBottomDeckEvent5B_FixRandomSeedAndStart(EventScene *scene)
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
            BeginEventSceneTimeline(g_sulphurBottomDeckEvent5BCameraScript, g_sulphurBottomDeckEvent5BTimeline);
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
                FadeOutAudioChannels(AUDIO_CHANNEL_MUSIC, 1638, 0);
                EVENT_START_STEP(scene, 1);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            }
    }
}

/* 0x800F7A48 */
void SulphurBottomDeckEvent5B_RunSkippableTimeline(EventScene *scene)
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
        }
    } else {
        scene->step = 2;
        scene->phase = 0;
    }
    AdvanceEventSceneTimeline();
}

/* JP 0x800FADA4; US 0x800FAE18 */
EventStep g_sulphurBottomDeckEvent5BTimeline[5] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent5B_FadeInAndStartVoice),
    EVENT_STEP(0, 1, 240, DoNothing),
    EVENT_STEP(0, 2, 225, SulphurBottomDeckEvent5B_PlayPlayerAnimations),
    EVENT_STEP(0, 3, 180, SulphurBottomDeckEvent5B_ExplodeAndWhiteOut),
    EVENT_END,
};

/* 0x800F7C44 */
void SulphurBottomDeckEvent5B_FadeInAndStartVoice(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            QueueVoiceClipSeek(0x1c);
            scene->cuePhase++;
            return;
        case 1:
            if (g_screenFadeDirection == 0) {
                QueueDiscVoiceClip(0x1c);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if (IsCurrentStreamPlaying() != 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                scene->cueSubPhase = 90;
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
