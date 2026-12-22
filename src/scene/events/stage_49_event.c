#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_spawn.h"
#include "entity_views.h"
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
#include "main_state_words.h"
#include "main_tables.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "ps1_libc.h"
#include "stage_49_scene_steps.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "yosyonke_gallery.h"

/* 0x800E7998 */
void Stage49EventCue3(EventScene *scene)
{
    switch (scene->cueTime) {
        case 0:
            g_playerFlags &= ~ENTITY_VISIBLE;
            break;
        case 115:
            AdvanceEventSceneCue(1);
            return;
    }
}

/* 0x800E7D04 */
void Stage49EventAlternateCue0(EventScene *scene)
{
    if (scene->cueTime == 0) {
        StartScreenFade(FADE_OUT_TO_BLACK_AT_ONCE, 0);
    }
    switch (scene->cuePhase) {
        case 0:
            PlayVoiceClip(0x14);
            scene->cuePhase++;
            break;
        case 1:
            if (IsCurrentStreamPlaying() != 0) {
                scene->cuePhase = 0;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                AdvanceEventSceneCue(1);
            }
            break;
    }
    EmitTexturedScreenPrimitive(0x10101);
}

/* 0x800E782C */
void Stage49EventCue2(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            PlaySoundAlways(0x2a0);
            g_playerFlags |= ENTITY_VISIBLE;
            RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 1, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            break;
        case 56:
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            SetMouthAnimation(&scene->playerFace, 1, 0);
            break;
        case 60:
            SetMouthAnimation(&scene->playerFace, 0, 0);
            break;
        case 300:
            SetEyeAnimation(&scene->playerFace, 2, 0);
            StartCameraShake(CAMERA_SHAKE_FORCE, 1024, 128);
            StartVibration(0x601, 0x810c0);
            break;
        case 310:
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x49;
            transition->area = 2;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->angle = 0;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800E7744 */
void Stage49EventCue1(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            PlaySoundAlways(0x2a5);
            PlaySoundAlways(0x29f);
            break;
        case 180:
            PlayVoiceClip(0x13);
            break;
    }
    if (scene->cueTime > 180) {
        if (IsCurrentStreamPlaying() != 0) {
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x49;
            transition->area = 1;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 16;
            transition->angle = 0;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            AdvanceEventSceneCue(1);
        }
    }
}

/* 0x800E7A8C */
void Stage49EventCue5(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            g_playerFlags |= ENTITY_VISIBLE;
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 2, 0);
            SetMouthAnimation(&scene->playerFace, 2, 0);
            break;
        case 120:
            StartScreenFade(FADE_OUT_TO_BLACK_SLOW, 0);
            break;
    }
    if (scene->cueTime > 120 && g_screenFadeDirection == 0) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x49;
        transition->area = 3;
        transition->posX = 2112;
        transition->posY = -880;
        transition->posZ = -13312;
        transition->angle = 0;
        transition->fadeOut = 0xff;
        transition->fadeIn = 0xff;
        StartCameraShake(CAMERA_SHAKE_FORCE, 0, 0);
        AdvanceEventSceneCue(1);
        return;
    }
    if ((scene->cueTime & 3) == 0) {
        NEXT_RANDOM2();
        StartCameraShake(CAMERA_SHAKE_FORCE, (g_randomSeed & 0x1ff) + 512, 128);
        StartVibration(0x601, 0x810c0);
    }
}

/* 0x800E8004 */
void Stage49EventAlternateCue3(EventScene *scene)
{
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            break;
        case 60:
            StartScreenFade(FADE_IN_FROM_BLACK_SLOW, 0);
            break;
        case 270:
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800E7C2C */
void Stage49EventCue6(EventScene *scene)
{
    Player *player;
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            break;
        case 60:
            player = &g_player;
            player->flags |= ENTITY_VISIBLE;
            player->rotation.heading = 2016;
            RequestPlayerAnimation(0x50, 9, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 0, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            StartScreenFade(FADE_IN_FROM_BLACK_SLOW, 0);
            break;
        case 270:
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800E7DAC */
void Stage49EventAlternateCue1(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            g_playerFlags |= ENTITY_VISIBLE;
            RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 1, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            return;
        case 90:
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            return;
        case 120:
            SetMouthAnimation(&scene->playerFace, 1, 0);
            return;
        case 155:
            SetMouthAnimation(&scene->playerFace, 1, 0);
            return;
        case 145:
        case 185:
            SetMouthAnimation(&scene->playerFace, 0, 0);
            return;
        case 210:
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x49;
            transition->area = 3;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->angle = 0;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            AdvanceEventSceneCue(1);
    }
}

/* 0x800E72EC */
void Stage49Event_SaveReturnSpotAndStart(EventScene *scene)
{
    Stage49SceneData *returnPose = &scene->actorTimeData.data.stage49;
    Player *player = &g_player;
    uint8_t *track;
    uint8_t sceneFlags;
    switch (scene->phase) {
        case 0:
            if (IsGameFlagSet(0x5c1) == 0) {
                BeginEventSceneTimeline(g_stage49EventCameraScript, g_stage49EventTimeline);
                returnPose->stage = 16;
                returnPose->area = 0;
                returnPose->x = 2048;
                returnPose->y = -881;
                returnPose->z = -13312;
                returnPose->heading = ANGLE_180;
                SetGameFlag(FLAG_AREA_VISITED_BASE + 0x20);
            } else {
                BeginEventSceneTimeline(g_stage49EventAlternateCameraScript, g_stage49EventAlternateTimeline);
                returnPose->stage = 4;
                returnPose->area = 0;
                returnPose->x = 264;
                returnPose->y = -1;
                returnPose->z = 320;
                returnPose->heading = 0;
            }
            ResetSceneViewState();
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                track = (uint8_t *)&scene->playerFace;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                InitializeDualMotionTrack(track, g_stage49EventPlayerEyeAnimations,
                                          g_stage49EventPlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                AdvanceEventSceneTimeline();
                sceneFlags = scene->flags;
                EVENT_START_STEP(scene, 1);
                scene->flags = sceneFlags | EVENT_SKIP_LOCKED;
            }
    }
}

/* 0x800E7470 */
void Stage49Event_RunSkippableTimelineAndFace(EventScene *scene)
{
    if (scene->timeline->part != 0xff) {
        scene->timeline->run(scene);
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        StartScreenFade(FADE_DIM_TO_BLACK, 0);
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
    AdvanceMotionTrack(&scene->playerFace);
}

/* 0x800EC8C0 */
EventStep g_stage49EventTimeline[8] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, Stage49EventCue0), EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, Stage49EventCue1),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, Stage49EventCue2), EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, Stage49EventCue3),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, Stage49EventCue4), EVENT_STEP(0, 5, EVENT_UNTIL_TOLD, Stage49EventCue5),
    EVENT_STEP(0, 6, EVENT_UNTIL_TOLD, Stage49EventCue6), EVENT_END,
};

/* 0x800EC900 */
EventStep g_stage49EventAlternateTimeline[5] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, Stage49EventAlternateCue0),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, Stage49EventAlternateCue1),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, Stage49EventAlternateCue2),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, Stage49EventAlternateCue3),
    EVENT_END,
};

/* 0x800E7500 */
void Stage49Event_ReturnPlayerAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Stage49SceneData *returnPose = &scene->actorTimeData.data.stage49;
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = returnPose->stage;
                transition->area = returnPose->area;
                transition->posX = returnPose->x;
                transition->posY = returnPose->y;
                transition->posZ = returnPose->z;
                transition->angle = returnPose->heading;
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
                scene->phase++;
            }
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            g_playerFlags |= ENTITY_VISIBLE;
            FinishEventScene();
            return;
    }
}

/* 0x800E7674 */
void Stage49EventCue0(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 1:
            scene->flags &= ~EVENT_SKIP_LOCKED;
            g_playerFlags &= ~ENTITY_VISIBLE;
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            PlaySoundAlways(0x2a4);
            break;
        case 120:
            transition->state = -1;
            transition->stage = 0x49;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->area = 0;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->angle = 0;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            AdvanceEventSceneCue(1);
            break;
    }
    EmitTexturedScreenPrimitive(0x42606060);
    EmitTexturedScreenPrimitive(0x22686868);
}

/* 0x800E7F20 */
void Stage49EventAlternateCue2(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            g_playerFlags &= ~ENTITY_VISIBLE;
            break;
        case 375:
            StartScreenFade(FADE_OUT_TO_BLACK_SLOW, 0);
            break;
    }
    if (scene->cueTime > 375 && g_screenFadeDirection == 0) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x49;
        transition->area = 2;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->fadeOut = 0xff;
        transition->fadeIn = 0xff;
        AdvanceEventSceneCue(1);
    }
}

/* 0x800E79F0 */
void Stage49EventCue4(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            break;
        case 175:
            transition->state = -1;
            transition->stage = 0x49;
            transition->area = 1;
            transition->posZ = 16;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->posX = 0;
            transition->posY = 0;
            transition->angle = 0;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            AdvanceEventSceneCue(1);
            break;
    }
}
