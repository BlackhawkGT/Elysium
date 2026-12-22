#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_bin_gameplay.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "game_records.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_spawn_helpers.h"
#include "stage_1c_event_data.h"
#include "stage_1c_event_end.h"
#include "stage_1c_spawns.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "title_screen.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_development_weapon_list.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F027C */
void PlayStage1CEvent(EventScene *scene)
{
    g_stage1CEventProgress = (Stage1CEventData *)&scene->actorTimeData.actor.actorTime;
    g_stage1CEventProgress->actorTime = scene->cueTime;
    g_stage1CEventProgress->actorPart = scene->part;
    g_stage1CEventProgress->actorCue = scene->cue;
    g_stage1CEventSteps[scene->step](scene);
}

/* 0x800F06FC */
void Stage1CEvent_Part0Cue0(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime > 64) {
                scene->entitiesData.bodies[2]->spawn.spawnSettings = 0x8030406;
                scene->entitiesData.bodies[1]->spawn.settings.spawnSetting2 = 1;
                scene->cuePhase++;
            }
            break;
        case 2:
            if (scene->cueTime > 96) {
                RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
            }
            break;
        case 3:
            if (scene->cueTime > 160) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
    AdvanceEventMotionTracks(scene, g_stage1CEventPart0Cue0EyeCues, g_stage1CEventPart0Cue0MouthCues);
}

/* 0x800F0820 */
void Stage1CEvent_Part0Cue1(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime >= 245) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            break;
    }
    AdvanceEventMotionTracks(scene, g_stage1CEventPart0Cue1EyeCues, g_stage1CEventPart0Cue1MouthCues);
}

/* 0x800F0D98 */
void Stage1CEvent_Part3Cue0(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
            g_playerAnimationFrozen = 1;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 200) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F1164 */
void Stage1CEvent_Part4Cue1(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime >= 100) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F12E4 */
void Stage1CEvent_Part4Cue4(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting = 10;
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting2 = 8;
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime >= 50) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F1374 */
void Stage1CEvent_Part4Cue5(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting = 6;
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting2 = 4;
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime >= 40) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F1404 */
void Stage1CEvent_Part4Cue6(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime >= 104) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F147C */
void Stage1CEvent_Part4Cue7(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime >= 200) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                GoToStage1CArea(1);
            }
    }
}

/* 0x800F15DC */
void Stage1CEvent_Part5Cue1(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting = 6;
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting2 = 8;
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime >= 1835) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F166C */
void Stage1CEvent_Part5Cue2(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting = 10;
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting2 = 8;
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime >= 60) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F16FC */
void Stage1CEvent_Part5Cue3(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting = 6;
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting2 = 4;
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime >= 200) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                GoToStage1CArea(0);
            }
    }
}

/* 0x800F1D1C */
void Stage1CEvent_Part7Cue2(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 366) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F1D98 */
void Stage1CEvent_Part7Cue3(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 345) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F1E14 */
void Stage1CEvent_Part7Cue4(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 112) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F1F0C */
void Stage1CEvent_Part7Cue6(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 376) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F1F88 */
void Stage1CEvent_Part7Cue7(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 275) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                GoToStage1CArea(4);
                return;
            }
            break;
    }
}

/* 0x800F200C */
void Stage1CEvent_Part8Cue0(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
            Stage1C_SpawnCutsceneLightEffectWithColor(0x50, 0x46, 0, 2);
            break;
        case 1:
            if (scene->cueTime >= 274) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F209C */
void Stage1CEvent_Part8Cue1(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 590) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F2118 */
void Stage1CEvent_Part8Cue2(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 397) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F2194 */
void Stage1CEvent_Part8Cue3(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 480) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F2210 */
void Stage1CEvent_Part8Cue4(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 320) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                GoToStage1CArea(3);
                return;
            }
            break;
    }
}

/* 0x800F08B8 */
void Stage1CEvent_Part0Cue2(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime > 30) {
                RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
            }
            break;
        case 2:
            if (scene->cueTime <= 190) {
                return;
            }
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
            GoToStage1CArea(2);
            return;
    }
}

/* 0x800F0E34 */
void Stage1CEvent_Part3Cue1(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime >= 190) {
                scene->flags |= EVENT_SKIP_LOCKED;
                StartScreenFade(FADE_OUT_TO_WHITE, 0);
                scene->cuePhase++;
            }
            break;
        case 2:
            if (g_screenFadeDirection != 0) {
                return;
            }
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
            return;
    }
}

/* 0x800F185C */
void Stage1CEvent_Part6Cue1(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting = 6;
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime >= 140) {
                RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if (scene->cueTime >= 220) {
                RequestPlayerAnimation(0x87, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if (scene->cueTime >= 670) {
                scene->flags |= EVENT_SKIP_LOCKED;
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                scene->cuePhase++;
                return;
            }
            break;
        case 4:
            if (g_screenFadeDirection == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F1AD0 */
void Stage1CEvent_Part6Cue3(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (g_screenFadeDirection == 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
                scene->cuePhase++;
            }
            break;
        case 2:
            if (scene->cueTime < 120) {
                return;
            }
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
            GoToStage1CArea(4);
            return;
    }
}

/* 0x800F238C */
void Stage1CEvent_Part9Cue2(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
            return;
        case 1:
            if (scene->cueTime >= 380) {
                StartScreenFade(FADE_OUT_TO_BLACK_SLOWER, 0);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                scene->counter = 0;
                scene->cuePhase++;
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                return;
            }
            break;
        case 3:
            if (++scene->counter > 195) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F0F08 */
void Stage1CEvent_Part3Cue2(EventScene *scene)
{
    uint8_t *(*entities)[32];
    Unit *unit;
    entities = &scene->entitiesData.entities;
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            StartScreenFade(FADE_IN_FROM_WHITE_SLOWER, 0);
            g_playerAnimationFrozen = 0;
            ((EntityBody *)(*entities)[0])->spawn.settings.spawnSetting2 = 4;
            unit = CreateStageUnit();
            if (unit != 0) {
                unit->flags = ENTITY_ACTIVE;
                unit->type = 0x19;
                unit->subtype = 3;
                unit->variant = 0x80;
                unit->spawnFlags |= SPAWN_LATE_UPDATE;
                unit->spawn.spawnSettings = 0;
                unit->position.x = 368;
                unit->position.y = -745;
                unit->position.z = 5552;
            }
            scene->cuePhase++;
            break;
        case 1:
            if (g_screenFadeDirection != 0 || scene->cueTime < 120) {
                break;
            }
            scene->flags &= ~EVENT_SKIP_LOCKED;
            RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
            break;
        case 2:
            if (scene->cueTime >= 160) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            break;
    }
    AdvanceEventMotionTracks(scene, g_stage1CEventPart3Cue2EyeCues, g_stage1CEventPart3Cue2MouthCues);
}

/* 0x800F02E4 */
void Stage1CEvent_LoadVoiceAndStart(EventScene *scene)
{
    uint8_t *track;
    Player *player = &g_player;
    uint8_t sceneFlags;
    switch (scene->phase) {
        case 0:
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            ControlEntityPools(0xefe, POOLS_REMOVE);
            scene->flags |= EVENT_SKIP_LOCKED;
            BeginEventSceneTimeline(g_stage1CEventCameraScript, g_stage1CEventTimeline);
            ResetSceneViewState();
            AdvanceEventSceneTimeline();
            scene->phase++;
            return;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
                track = (uint8_t *)&scene->playerFace;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                InitializeDualMotionTrack(track, g_stage1CEventPlayerEyeAnimations,
                                          g_stage1CEventPlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                PLAYER_DATA(player)->velocity.vector.words.zAndPad = 0;
                PLAYER_DATA(player)->velocity.vector.packed.xy = 0;
                PLAYER_DATA(player)->acceleration.vector.words.zAndPad = 0;
                PLAYER_DATA(player)->acceleration.vector.packed.xy = 0;
                SpawnEventEntity(g_stage1CEventCutsceneLightEffect);
                QueueVoiceClipSeek(0x11);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_SEEKING) == 0 && g_drawBufferIndex == 0 && g_screenFadeDirection == 0) {
                QueueDiscVoiceClip(0xd);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                sceneFlags = scene->flags;
                EVENT_START_STEP(scene, 1);
                scene->flags = sceneFlags & ~EVENT_SKIP_LOCKED;
            }
    }
}

/* 0x800F1794 */
void Stage1CEvent_Part6Cue0(EventScene *scene)
{
    Player *player;
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            player = &g_player;
            player->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0x2000000;
            player->position.components.z.value = 0x15800000;
            player->position.components.y.value = GetEntityFloorHeight((EntityBody *)player);
            player->rotation.heading = 0;
            RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
        case 1:
            if (scene->cueTime >= 511) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F098C */
void Stage1CEvent_Part0Cue3(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            player->flags &= ~(ENTITY_ACTIVE | ENTITY_VISIBLE);
            scene->cuePhase++;
        case 1:
            if (scene->cueTime > 200) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                scene->cuePhase++;
            }
            break;
        case 2:
            if (g_screenFadeDirection != 0) {
                return;
            }
            if (scene->cueTime < 276) {
                return;
            }
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
            GoToStage1CArea(5);
            return;
    }
}

/* 0x800F14FC */
void Stage1CEvent_Part5Cue0(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            g_player.flags &= ~(ENTITY_ACTIVE | ENTITY_VISIBLE);
            scene->cuePhase++;
        case 1:
            if (scene->cueTime >= 50) {
                scene->entitiesData.bodies[0]->spawn.settings.spawnSetting = 10;
                scene->entitiesData.bodies[0]->spawn.settings.spawnSetting2 = 8;
                scene->cuePhase++;
            }
            break;
        case 2:
            if (scene->cueTime < 160) {
                return;
            }
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
            return;
    }
}

/* 0x800F1BAC */
void Stage1CEvent_Part7Cue0(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            g_modelBufferIndex ^= 1;
            SelectActorRenderBuffer();
            SpawnEventEntity(&g_stage1CEventPart7Entities.tron);
            SpawnEventEntity(&g_stage1CEventPart7Entities.teisel);
            SpawnEventEntity(&g_stage1CEventPart7Entities.sulphurBottomVent);
            Stage1C_SpawnCutsceneLightEffectWithColor(0x50, 0x46, 0, 2);
            scene->cuePhase++;
        case 1:
            if (scene->cueTime >= 594) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                GoToStage1CArea(3);
            }
            break;
    }
}

/* 0x800F0A84 */
void Stage1CEvent_Part1Cue0(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            scene->cuePhase++;
        case 1:
            if (scene->cueTime > 1015 && g_screenFadeDirection == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F0B1C */
void Stage1CEvent_Part2Cue0(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime > 202) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F0B94 */
void Stage1CEvent_Part2Cue1(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime > 358) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                GoToStage1CArea(0);
            }
    }
}

/* 0x800F11DC */
void Stage1CEvent_Part4Cue2(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting2 = 4;
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime >= 100) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F1260 */
void Stage1CEvent_Part4Cue3(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting2 = 8;
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime >= 100) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F1C94 */
void Stage1CEvent_Part7Cue1(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            g_stage1CEventProgress->cutsceneLightEffect->state = 2;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 120) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F2310 */
void Stage1CEvent_Part9Cue1(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 120) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F0C14 */
void Stage1CEvent_Part2Cue2(EventScene *scene)
{
    Player *player;
    uint8_t sceneFlags;
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            player = &g_player;
            scene->flags |= EVENT_SKIP_LOCKED;
            player->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0x2000000;
            player->position.components.z.value = 0x15800000;
            player->position.components.y.value = GetEntityFloorHeight((EntityBody *)player);
            player->rotation.heading = 0;
            BeginCurrentStreamFade(8);
            scene->cuePhase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0xa3);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0x11);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0 && g_drawBufferIndex == 0 && scene->cueTime > 90) {
                QueueDiscVoiceClip(0x11);
                scene->cuePhase++;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                sceneFlags = scene->flags;
                EVENT_RESET_CUE_PHASES(scene);
                scene->flags = sceneFlags & ~EVENT_SKIP_LOCKED;
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F1988 */
void Stage1CEvent_Part6Cue2(EventScene *scene)
{
    Player *player;
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            player = &g_player;
            player->flags &= ~(ENTITY_ACTIVE | ENTITY_VISIBLE);
            scene->flags |= EVENT_SKIP_LOCKED;
            BeginCurrentStreamFade(8);
            scene->cuePhase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0xa4);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0x19);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0 && g_drawBufferIndex == 0) {
                QueueDiscVoiceClip(0x19);
                scene->cuePhase++;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                GoToStage1CArea(2);
            }
    }
}

/* 0x800F053C */
void Stage1CEvent_ChangeStageAndFinish(EventScene *scene)
{
    Stage1CArrival arrival;
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    arrival.spot = g_stage1CArrival;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetAllMessageBoxes(1);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x26);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x3e;
                transition->area = 3;
                AREA_TRANSITION_DATA(transition)->position.words[0] = arrival.words[0];
                AREA_TRANSITION_DATA(transition)->position.words[1] = arrival.words[1];
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
                scene->phase++;
                return;
            }
            break;
        case 3:
            if (transition->state == 0) {
                player->holdAnimation = 0;
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player->flags |= (ENTITY_ACTIVE | ENTITY_VISIBLE);
                /* -1 clears the pending voice clip seek. */
                SetPendingVoiceClipSeek(-1);
                IncrementSceneCommandCounter();
                FinishEventScene();
            }
    }
}

/* 0x800F24A8 */
void GoToStage1CArea(uint8_t area)
{
    AreaTransition *transition = &g_areaTransition;
    transition->state = -1;
    transition->stage = 0x1c;
    transition->placement = 0;
    transition->doorId = 0;
    transition->doorParam = 0;
    transition->area = area;
    transition->posX = 0;
    transition->posY = 0;
    transition->posZ = 0;
    transition->angle = 0;
    transition->fadeOut = 0xff;
    transition->fadeIn = 0xff;
}

/* 0x800F25F0 */
void Stage1C_SpawnCutsceneLightEffectWithColor(uint32_t red, uint32_t green, uint8_t blue, uint8_t colorCode)
{
    Unit *stageUnit;
    stageUnit = CreateStageUnit();
    g_stage1CEventProgress->cutsceneLightEffect = stageUnit;
    if (g_stage1CEventProgress->cutsceneLightEffect != 0) {
        g_stage1CEventProgress->cutsceneLightEffect->flags = ENTITY_ACTIVE;
        g_stage1CEventProgress->cutsceneLightEffect->type = 0x19;
        g_stage1CEventProgress->cutsceneLightEffect->subtype = 5;
        /* The original ORs in zero here. */
        g_stage1CEventProgress->cutsceneLightEffect->spawnFlags |= 0;
        g_stage1CEventProgress->cutsceneLightEffect->spawn.spawnSettings =
            (colorCode << 24) | (blue << 16) | ((green & 0xff) << 8) | (red & 0xff);
    }
}

/* 0x800F1078 */
void Stage1CEvent_Part4Cue0(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            g_modelBufferIndex ^= 1;
            SelectActorRenderBuffer();
            RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
            RemoveEventEntity(g_stage1CEventWeatherParticles);
            SpawnEventEntity(&g_stage1CEventPart4Entities.weatherParticles);
            SpawnEventEntity(&g_stage1CEventPart4Entities.sera);
            SpawnEventEntity(&g_stage1CEventPart4Entities.geetzHumanForm);
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 190) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F04B0 */
void RunEventTimelineAndAnimatePlayerFace_NoCueCheck(EventScene *scene)
{
    if (scene->timeline->part != 0xff) {
        scene->timeline->run(scene);
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
    AdvanceMotionTrack(&scene->playerFace);
}

/* 0x800F24F0 */
void AdvanceEventMotionTracks(EventScene *scene, FaceCue *primaryKeys, FaceCue *secondaryKeys)
{
    FaceCue *primaryKey;
    FaceCue *key;
    int i;
    FaceCue *nextKeys[2];
    primaryKey = primaryKeys + g_stage1CEventProgress->eyeKeyData.eye.eyeKey;
    nextKeys[0] = primaryKey;
    nextKeys[1] = secondaryKeys + g_stage1CEventProgress->eyeKeyData.eye.mouthKey;
    for (i = 0; i < 2; i++) {
        key = nextKeys[i];
        if (key->frame != FACE_CUES_END && (int)key->frame <= g_stage1CEventProgress->actorTime) {
            if (i != 0) {
                SetMouthAnimation(&scene->playerFace, key->animation, key->step);
            } else {
                SetEyeAnimation(&scene->playerFace, nextKeys[0]->animation, nextKeys[0]->step);
            }
            g_stage1CEventProgress->eyeKeyData.keys[i]++;
        }
    }
}

/* 0x800F1E90 */
void Stage1CEvent_Part7_WaitForCueTime520(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 520) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F2294 */
void Stage1CEvent_Part9_WaitForCueTime520(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            g_stage1CEventProgress->eyeKeyData.trackKeys = 0;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 520) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}
