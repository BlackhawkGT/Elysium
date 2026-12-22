#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "background_layers.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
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
#include "main_functions.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "race_state.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_control.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "screen_fade_state.h"
#include "shop_tables.h"
#include "stage39_arrival_scene_steps.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800EC7EC */
void Stage39Event05_Part0Cue8(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_playerPosX.parts.units = 80 - *(short *)&scene->cueTime;
            if (scene->cueTime == 16) {
                scene->flags &= ~EVENT_NEVER_SKIP;
                scene->cuePhase++;
            }
            break;
        case 1:
            switch (scene->cueTime) {
                case 40:
                    RequestPlayerAnimation(0x90, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 0x10, 0);
                    SetMouthAnimation(&scene->playerFace, 0xb, 0);
                    return;
                case 80:
                    SetMouthAnimation(&scene->playerFace, 0x14, 0);
                    return;
                case 130:
                    SetMouthAnimation(&scene->playerFace, 0xb, 0);
                    return;
                case 230:
                    SetEyeAnimation(&scene->playerFace, 0x11, 0);
                    SetMouthAnimation(&scene->playerFace, 0x15, 0);
                    return;
                case 280:
                    RequestPlayerAnimation(0x91, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 0x12, 0);
                    SetMouthAnimation(&scene->playerFace, 0x11, 0);
                    return;
            }
            break;
    }
}

/* 0x800EC240 */
void Stage39Event05_Part0Cue6(EventScene *scene)
{
    EntityHeader *actor;
    switch (scene->cuePhase) {
        case 0:
            switch (scene->cueTime) {
                case 0:
                    ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                    g_playerFlags |= ENTITY_VISIBLE;
                    RequestPlayerAnimation(0x88, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 0xc, 0);
                    SetMouthAnimation(&scene->playerFace, 10, 0);
                    PlaySound(0x29f);
                    scene->actorTimeData.data.stage39Event05.soundPlaying = 1;
                    break;
                case 390:
                    RequestPlayerAnimation(0x89, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 0xb, 0);
                    SetMouthAnimation(&scene->playerFace, 0xc, 0);
                    break;
                case 520:
                    RequestPlayerAnimation(0x8a, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 0xb, 0);
                    SetMouthAnimation(&scene->playerFace, 0xd, 0);
                    break;
                case 750:
                    SetMouthAnimation(&scene->playerFace, 0xe, 0);
                    break;
                case 770:
                    SetMouthAnimation(&scene->playerFace, 0xf, 0);
                    break;
                case 780:
                    SetMouthAnimation(&scene->playerFace, 0xe, 0);
                    break;
                case 790:
                    SetMouthAnimation(&scene->playerFace, 0xf, 0);
                    break;
                case 1500:
                    RequestPlayerAnimation(0x8b, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 0xe, 0);
                    SetMouthAnimation(&scene->playerFace, 0xb, 0);
                    break;
                case 1690:
                    RequestPlayerAnimation(0x8c, 0, PLAYER_ANIMATION_RESTART);
                    break;
                case 1875:
                    RequestPlayerAnimation(0x8d, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 0xc, 0);
                    SetMouthAnimation(&scene->playerFace, 10, 0);
                    break;
                case 1920:
                    actor = scene->entitiesData.headers[7];
                    actor->spawn.settings.spawnSetting = 3;
                    actor->spawn.settings.spawnSetting2 = 0;
                    break;
                case 2140:
                    RequestPlayerAnimation(0x8e, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 0xc, 0);
                    SetMouthAnimation(&scene->playerFace, 0x10, 0);
                    break;
                case 2160:
                    SetMouthAnimation(&scene->playerFace, 0x10, 0);
                    break;
                case 2150:
                case 2190:
                    SetMouthAnimation(&scene->playerFace, 10, 0);
                    break;
                case 2290:
                    actor = scene->entitiesData.headers[7];
                    actor->spawn.settings.spawnSetting = 4;
                    actor->spawn.settings.spawnSetting2 = 0;
                    break;
                case 2310:
                    RequestPlayerAnimation(0x8f, 0, PLAYER_ANIMATION_RESTART);
                    break;
                case 2420:
                    if (IsCurrentStreamPlaying() != 0) {
                        BeginCurrentStreamFade(8);
                    }
                    scene->flags |= EVENT_NEVER_SKIP;
                    scene->cuePhase++;
                    break;
            }
            break;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            break;
    }
}

/* 0x800EBD6C */
void Stage39Event05_Part0Cue2(EventScene *scene)
{
    uint8_t *playerFlags = &g_playerFlags;
    if (scene->cueTime == 0) {
        *playerFlags &= ~ENTITY_VISIBLE;
        g_firstBackgroundLayerHeight = 620;
    }
}

/* 0x800EB9F4 */
void Stage39Event05_ChangeAreaAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    uint8_t *playerFlags = &g_playerFlags;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetAllMessageBoxes(0);
            if (scene->actorTimeData.data.stage39Event05.soundPlaying != 0) {
                PlaySound(0x2a0);
                scene->actorTimeData.data.stage39Event05.soundPlaying = 0;
            }
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                scene->phase++;
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x1e;
                transition->area = 0;
                transition->posX = 768;
                transition->posY = -1;
                transition->posZ = 768;
                transition->angle = 1024;
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
            }
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            *playerFlags |= ENTITY_VISIBLE;
            SetPendingVoiceClipSeek(-1);
            FinishEventScene();
            return;
    }
}

/* 0x800EBC28 */
void Stage39Event05_Part0Cue1(EventScene *scene)
{
    EntityHeader *actor;
    Player *player = &g_player;
    if (scene->cueTime == 0) {
        ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
        player->flags |= ENTITY_VISIBLE;
        EVENT_RESET_CUE_PHASES(scene);
        g_backgroundLayers[0].height = 400;
        g_backgroundLayers[0].speed[0] = 384;
        PlaySound(0x29f);
        scene->actorTimeData.data.stage39Event05.soundPlaying = 1;
    }
    switch (scene->cueTime) {
        case 0:
            RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 0, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            return;
        case 30:
            SetEyeAnimation(&scene->playerFace, 1, 0);
            return;
        case 65:
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 0, 0);
            actor = scene->entitiesData.headers[2];
            actor->spawn.settings.spawnSetting = 1;
            actor->spawn.settings.spawnSetting2 = 0;
            return;
        case 110:
            SetEyeAnimation(&scene->playerFace, 2, 0);
    }
}

/* 0x800EC5D0 */
void Stage39Event05_Part0Cue7(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_playerPosX.parts.units = *(short *)&scene->cueTime + 64;
            if (scene->cueTime == 16) {
                scene->cueSubPhase = 0;
                scene->actorTimeData.data.stage39Event05.question = 0;
                scene->cuePhase++;
            }
            break;
        case 1:
            switch (scene->cueSubPhase) {
                case 0:
                    OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_STAGE_39_TALK_MENU);
                    scene->cueSubPhase++;
                case 1:
                    if (GetMessageBoxStatus(0) == 0) {
                        if (IsGameFlagSet(FLAG_GROUP_STAGE)) {
                            scene->actorTimeData.data.stage39Event05.question = 0;
                        } else if (IsGameFlagSet(FLAG_GROUP_STAGE + 1)) {
                            scene->actorTimeData.data.stage39Event05.question = 1;
                        } else if (IsGameFlagSet(FLAG_GROUP_STAGE + 2)) {
                            scene->actorTimeData.data.stage39Event05.question = 2;
                        } else if (IsGameFlagSet(FLAG_GROUP_STAGE + 3)) {
                            scene->actorTimeData.data.stage39Event05.question = 3;
                        }
                        scene->cueSubPhase++;
                        return;
                    }
                    break;
                case 2:
                    if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                        QueueVoiceClipSeek(
                            g_stage39Event05AnswerVoices[scene->actorTimeData.data.stage39Event05.question]);
                        scene->cueSubPhase++;
                        return;
                    }
                    break;
                case 3:
                    if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                        QueueDiscVoiceClip(
                            g_stage39Event05AnswerVoices[scene->actorTimeData.data.stage39Event05.question]);
                        scene->cueSubPhase++;
                        return;
                    }
                    break;
                case 4:
                    if (IsCurrentStreamPlaying() != 0) {
                        scene->cueSubPhase++;
                        return;
                    }
                    break;
                case 5:
                    if (scene->actorTimeData.data.stage39Event05.question != 3) {
                        if (IsGameFlagSet(scene->actorTimeData.data.stage39Event05.question + FLAG_GROUP_STAGE) == 0 &&
                            IsCurrentStreamStopped() != 0) {
                            scene->cueSubPhase = 0;
                            return;
                        }
                    } else {
                        if (IsGameFlagSet(FLAG_GROUP_STAGE + 3) == 0) {
                            EVENT_RESET_CUE_PHASES(scene);
                            AdvanceEventSceneCue(1);
                            return;
                        }
                    }
            }
            break;
    }
}

/* 0x800EB7CC */
void Stage39Event05_LoadVoiceAndStart(EventScene *scene)
{
    Player *player = &g_player;
    void *track;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_stage39Event05CameraScript, g_stage39Event05Timeline);
            ResetSceneViewState();
            g_backgroundLayers[0].height = 600;
            player->flags &= ~ENTITY_VISIBLE;
            g_backgroundLayers[0].speed[0] = -768;
            AdvanceEventSceneTimeline();
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                track = &scene->playerFace;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0;
                player->position.components.y.value = 0;
                player->position.components.z.value = 0;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                InitializeDualMotionTrack(track, g_stage39Event05PlayerEyeAnimations,
                                          g_stage39Event05PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0x12);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(0x12);
                scene->phase++;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800EBD9C */
void Stage39Event05_Part0Cue3(EventScene *scene)
{
    EntityHeader *actor;
    int cueTime;
    if (scene->cueTime == 0) {
        g_playerFlags |= ENTITY_VISIBLE;
        EVENT_RESET_CUE_PHASES(scene);
    }
    switch (scene->cueTime) {
        case 0:
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 3, 0);
            SetMouthAnimation(&scene->playerFace, 1, 0);
            break;
        case 100:
            SetMouthAnimation(&scene->playerFace, 2, 0);
            break;
        case 240:
            SetMouthAnimation(&scene->playerFace, 1, 0);
            break;
        case 330:
            RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 4, 0);
            SetMouthAnimation(&scene->playerFace, 3, 0);
            actor = scene->entitiesData.headers[2];
            actor->spawn.settings.spawnSetting = 2;
            actor->spawn.settings.spawnSetting2 = 0;
            StartCameraShake(CAMERA_SHAKE_IF_STRONGER, 512, 16);
            StartVibration(0, 0x11820ff);
            break;
        case 350:
            SetEyeAnimation(&scene->playerFace, 5, 0);
            SetMouthAnimation(&scene->playerFace, 4, 0);
            break;
        case 440:
            SetEyeAnimation(&scene->playerFace, 6, 0);
            SetMouthAnimation(&scene->playerFace, 5, 0);
            break;
        case 520:
            SetMouthAnimation(&scene->playerFace, 4, 0);
            break;
        case 820:
            RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 7, 0);
            SetMouthAnimation(&scene->playerFace, 6, 0);
            break;
        case 920:
            RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 8, 0);
            SetMouthAnimation(&scene->playerFace, 7, 0);
            break;
    }
    cueTime = scene->cueTime - 330;
    if ((unsigned int)cueTime <= 32) {
        int angle = (cueTime << 6) & 0xfff;
        g_sceneCameraRoll = (rcossin_tbl[angle * 2] << 7) >> 12;
    } else {
        g_sceneCameraRoll = 0;
    }
}

/* 0x800F1CB4 */
EventStep g_stage39Event05Timeline[11] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, Stage39Event05_Part0Cue0),
    EVENT_STEP(0, 1, 130, Stage39Event05_Part0Cue1),
    EVENT_STEP(0, 2, 60, Stage39Event05_Part0Cue2),
    EVENT_STEP(0, 3, 1020, Stage39Event05_Part0Cue3),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, Stage39Event05_Part0Cue4),
    EVENT_STEP(0, 5, EVENT_UNTIL_TOLD, Stage39Event05_Part0Cue5),
    EVENT_STEP(0, 6, EVENT_UNTIL_TOLD, Stage39Event05_Part0Cue6),
    EVENT_STEP(0, 7, EVENT_UNTIL_TOLD, Stage39Event05_Part0Cue7),
    EVENT_STEP(0, 8, 320, Stage39Event05_Part0Cue8),
    EVENT_STEP(0, 9, EVENT_UNTIL_TOLD, Stage39Event05_Part0Cue9),
    EVENT_END,
};

/* 0x800EC010 */
void Stage39Event05_Part0Cue4(EventScene *scene)
{
    AreaTransition *transition;
    EntityBody *actor;
    switch (scene->cueTime) {
        case 0:
            RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 9, 0);
            SetMouthAnimation(&scene->playerFace, 9, 0);
            actor = scene->entitiesData.bodies[2];
            actor->spawn.settings.spawnSetting = 5;
            actor->spawn.settings.spawnSetting2 = 0;
            break;
        case 240:
            SetEyeAnimation(&scene->playerFace, 10, 0);
            SetMouthAnimation(&scene->playerFace, 8, 0);
            break;
        case 390:
            SetMouthAnimation(&scene->playerFace, 9, 0);
            break;
        case 530:
            RequestPlayerAnimation(0x87, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 0xb, 0);
            SetMouthAnimation(&scene->playerFace, 10, 0);
            break;
        case 605:
            transition = &g_areaTransition;
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x39;
            transition->area = 0;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->angle = 0;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800EC178 */
void Stage39Event05_Part0Cue5(EventScene *scene)
{
    AreaTransition *transition;
    if (scene->cueTime == 0) {
        g_playerFlags &= ~ENTITY_VISIBLE;
        g_backgroundLayers[0].height = 580;
        g_backgroundLayers[0].speed[0] = -384;
        PlaySound(0x2a0);
        scene->actorTimeData.data.stage39Event05.soundPlaying = 0;
        return;
    }
    if (scene->cueTime == 120) {
        transition = &g_areaTransition;
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x39;
        transition->area = 1;
        transition->posX = 64;
        transition->posY = 0;
        transition->posZ = -160;
        transition->angle = 0;
        transition->fadeOut = 0xff;
        transition->fadeIn = 0xff;
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800EBB7C */
void Stage39Event05_Part0Cue0(EventScene *scene)
{
    AreaTransition *transition;
    switch (scene->cueTime) {
        /* Any number below 300 compiles the same here. */
        case 0:
            break;
        case 300:
            g_backgroundLayers[0].height = 640;
            g_backgroundLayers[0].speed[0] = 0;
            break;
        case 565:
            transition = &g_areaTransition;
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x39;
            transition->area = 1;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = -184;
            transition->angle = 0;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800EC94C */
void Stage39Event05_Part0Cue9(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
    }
    switch (scene->cuePhase) {
        case 0:
            switch (scene->cueTime) {
                case 0:
                    RequestPlayerAnimation(0x92, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 0x13, 0);
                    SetMouthAnimation(&scene->playerFace, 0x12, 0);
                    FIObjectPlaced(&g_player); /* frame interpolation */
                    player->position.components.x.parts.units = 80;
                    player->rotation.heading = 96;
                    return;
                case 5:
                    RequestPlayerAnimation(0x93, 0, PLAYER_ANIMATION_RESTART);
                    return;
                case 30:
                    RequestPlayerAnimation(0x94, 0, PLAYER_ANIMATION_RESTART);
                    return;
                case 40:
                    RequestPlayerAnimation(0x95, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 0xc, 0);
                    return;
                case 80:
                    SetMouthAnimation(&scene->playerFace, 0x13, 0);
                    return;
                case 120:
                    SetMouthAnimation(&scene->playerFace, 0xd, 0);
                    return;
                case 200:
                    RequestPlayerAnimation(0x96, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 0xd, 0);
                    SetMouthAnimation(&scene->playerFace, 0x10, 0);
                    return;
                case 220:
                    RequestPlayerAnimation(0x97, 0, PLAYER_ANIMATION_RESTART);
                    SetMouthAnimation(&scene->playerFace, 10, 0);
                    return;
                case 224:
                    scene->cuePhase++;
                    return;
            }
            break;
        case 1:
            RequestPlayerAnimation(1, 4, PLAYER_ANIMATION_RESTART);
            player->rotation.heading += 2048;
            scene->cuePhase++;
        case 2:
            MoveEntityLocal((EntityBody *)player, 0, 0, -512);
            switch (scene->cueSubPhase) {
                case 0:
                    if (scene->cueTime == 250) {
                        StartScreenFade(FADE_OUT_TO_BLACK, 0);
                        scene->flags |= EVENT_SKIP_LOCKED;
                        scene->cueSubPhase++;
                        return;
                    }
                    break;
                case 1:
                    if (g_screenFadeDirection == 0) {
                        EVENT_RESET_CUE_PHASES(scene);
                        AdvanceEventSceneCue(1);
                        return;
                    }
                    break;
            }
            break;
    }
}
