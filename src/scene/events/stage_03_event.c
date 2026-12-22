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
#include "entity_allocation_views.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_functions.h"
#include "main_resource_update_values.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_task_switch.h"
#include "main_video_task.h"
#include "map_drawing.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "model_animation.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "player_weapon_aim_views.h"
#include "race_state.h"
#include "random.h"
#include "render_functions.h"
#include "runtime_startup.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "shop_tables.h"
#include "sound_names.h"
#include "stage_03_event_entities.h"
#include "stage_03_slow_motion_spawns.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "title_screen.h"
#include "townsperson.h"
#include "units.h"
#include "weapon.h"
#include "weapon_development_weapon_list.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_units.h"

/* 0x800F3720 */
void Stage03Event_BreakMapAndShake(EventScene *scene)
{
    Unit *unit;
    int i;
    int16_t *sinTable;
    int16_t *cosTable;
    Stage03BattleEffectPosition *position;
    switch (scene->cueTime) {
        case 0:
            scene->counter = 0;
            break;
        case 650:
            ControlEntityPools(POOLS_AREA_UNITS, POOLS_REMOVE);
            SpawnStage03EventSnowstormOverlay(1, 0x962);
            break;
        case 660:
            SetMapPieceState(g_mapCells[g_mapCellCountX * (66 - g_mapCellMinZ) + (70 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (66 - g_mapCellMinZ) + (72 - g_mapCellMinX)].attribute, 1);
            break;
        case 670:
            scene->actorTimeData.data.stage03.soundStep = 1;
            StartCameraShake(CAMERA_SHAKE_IF_STRONGER, 2048, 256);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (66 - g_mapCellMinZ) + (70 - g_mapCellMinX)].attribute, 0);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (66 - g_mapCellMinZ) + (72 - g_mapCellMinX)].attribute, 0);
            i = 0;
            sinTable = g_sinTable64;
            cosTable = g_cosTable64;
            position = g_stage03EventCutsceneBattleEffectPositions;
            do {
                unit = CreateStageUnit();
                if (unit != 0) {
                    unit->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                    unit->type = 0xF;
                    unit->spawnFlags |= SPAWN_LATE_UPDATE;
                    unit->variant = 3;
                    ((Stage03BattleEffectUnit *)unit)->placement.position.position = position->position;
                    unit->spawn.settings.spawnSetting = (sinTable[(i << 4) & 0x30] >> 10) + 74;
                    unit->spawn.settings.spawnSetting2 = 40 - (cosTable[(i << 4) & 0x30] >> 8);
                    unit->spawn.settings.spawnSetting3 = (cosTable[(i << 4) & 0x30] >> 8) + 30;
                    unit->spawn.settings.spawnSetting4 = 0x10;
                }
                position++;
                i++;
            } while (i < 20);
            break;
    }
    if (scene->cueTime > 670) {
        SpawnStageUnits0F(scene, g_stage03EventCutsceneBattleEffectSpots, 8);
        scene->counter++;
    }
}

/* 0x800F36AC */
void Stage03Event_RemoveModelsAndShowEntity(EventScene *scene)
{
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(POOLS_SPAWNED_MODELS, POOLS_REMOVE);
            EVENT_RESET_CUE_PHASES(scene);
            break;
        case 60:
            *scene->entitiesData.entities[31] |= ENTITY_VISIBLE;
            return;
    }
}

/* 0x800F4AB8 */
void SpawnScheduledEffects(EventScene *scene)
{
    SmallEntity *smallEntity;
    short spawnTime;
    while (scene->cueTime >= scene->actorTimeData.data.stage03.schedule->time >> 2) {
        spawnTime = scene->actorTimeData.data.stage03.schedule->time;
        if (spawnTime == 0x7FFF) {
            return;
        }
        if (scene->cueTime == spawnTime >> 2 && (smallEntity = CreateSmallEntity()) != 0) {
            smallEntity->type = 0xE;
            smallEntity->flags |= ENTITY_ACTIVE;
            smallEntity->variant = *(uint8_t *)&scene->actorTimeData.data.stage03.schedule->time & 3;
            smallEntity->spawnFlags |= SPAWN_LATE_UPDATE;
            smallEntity->position.x = scene->actorTimeData.data.stage03.schedule->x;
            smallEntity->position.y = scene->actorTimeData.data.stage03.schedule->y;
            smallEntity->position.z = scene->actorTimeData.data.stage03.schedule->z;
            smallEntity->spawn.values.spawnValue =
                smallEntity->variant == 0 ? scene->actorTimeData.data.stage03.interval : 0;
        }
        scene->actorTimeData.data.stage03.schedule++;
    }
}

/* 0x800F34E4 */
void Stage03Event_ShowEntityAndWait(EventScene *scene)
{
    if (scene->cueTime == 0) {
        *scene->entitiesData.entities[31] |= ENTITY_VISIBLE;
    }
    if (scene->cueTime >= 400 && g_drawBufferIndex == 0) {
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800F2958 */
void Stage03Event_FadeOutAndRestartMainFlow(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            g_ticksPerFrame = 2;
            if (scene->actorTimeData.data.stage03.slowMotion != 0) {
                PlaySound(SOUND_SLOW_MOTION_END);
            }
            if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) == 0) {
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0x3ff, 0);
            }
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0 && AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                scene->phase++;
            }
            break;
        case 2:
            FinishEventScene();
            StopAllSound();
            g_mainFlowStateAll = 2;
            RestartCurrentTask(MainFlowTaskLoop);
            return;
    }
}

/* 0x800F4BC0 */
void Stage03Event_RunLoopingSound(EventScene *scene)
{
    int soundHandle;
    switch (scene->actorTimeData.data.stage03.soundStep) {
        case 0:
            return;
        case 1:
            soundHandle = StartLoopingSoundAt(0xD7, 0, scene->actorTimeData.data.stage03.soundVolume);
            scene->actorTimeData.data.stage03.soundHandle = (char)soundHandle;
            RestoreAudioChannelLevels(0x20, 0x3fff, 0);
            if (scene->actorTimeData.data.stage03.soundHandle != 0) {
                scene->actorTimeData.data.stage03.soundStep = 2;
                return;
            }
            break;
        case 2:
            MoveLoopingSound(scene->actorTimeData.data.stage03.soundHandle, 0,
                             scene->actorTimeData.data.stage03.soundVolume);
            return;
        case 3:
            FadeAudioChannelsToLevel(0x20, 0x3fff, scene->actorTimeData.data.stage03.channelLevel, 0);
            MoveLoopingSound(scene->actorTimeData.data.stage03.soundHandle, 0,
                             scene->actorTimeData.data.stage03.soundVolume);
            scene->actorTimeData.data.stage03.soundStep = 2;
            return;
        case 4:
            RestoreAudioChannelLevels(0x20, 0x3fff, 0);
            MoveLoopingSound(scene->actorTimeData.data.stage03.soundHandle, 0,
                             scene->actorTimeData.data.stage03.soundVolume);
            scene->actorTimeData.data.stage03.soundStep = 2;
    }
}

/* 0x800F283C */
void Stage03Event_StartTimeline(EventScene *scene)
{
    uint8_t sceneFlags;
    Player *player = &g_player;
    BeginEventSceneTimeline(g_stage03EventCameraScript, g_stage03EventTimeline);
    player->flags &= ~ENTITY_VISIBLE;
    scene->actorTimeData.data.stage03.channelLevel = 0x3fff;
    scene->actorTimeData.data.stage03.slowMotion = 0;
    scene->actorTimeData.data.stage03.soundStep = 0;
    scene->actorTimeData.data.stage03.soundHandle = 0;
    scene->actorTimeData.data.stage03.soundVolume = 0;
    sceneFlags = scene->flags;
    scene->flags = sceneFlags | EVENT_SKIP_LOCKED;
    EVENT_START_STEP(scene, 1);
    AdvanceEventSceneTimeline();
}

/* 0x800F2B94 */
void Stage03Event_EndSlowMotionAndPlayVoice(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            PlaySound(SOUND_SLOW_MOTION_END);
            scene->actorTimeData.data.stage03.slowMotion = 0;
            scene->cuePhase++;
            break;
        case 1:
            QueueDiscFile(0x44);
            scene->counter = 0;
            scene->cuePhase++;
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(9);
                scene->cuePhase++;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0 && scene->counter >= 300) {
                /* Starts the requested voice clip. */
                QueueDiscVoiceClip(9);
                scene->cuePhase++;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
                scene->counter = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
    if ((scene->flags & EVENT_PAUSED) == 0) {
        scene->counter++;
    }
}

/* 0x800F3200 */
void Stage03Event_CreateTwelveModels(EventScene *scene)
{
    Model *model;
    int i;

    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_SPAWNED_MODELS, POOLS_REMOVE);
            RemoveEventEntity(&g_stage03SlowMotionEntities.yunaArm);
            for (i = 0; i < 12; i++) {
                model = CreateStageModel();
                if (model == 0) {
                    break;
                }
                model->spawn.spawnSettings = 0;
                model->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                model->spawnFlags |= 2;
                model->spawn.settings.spawnSetting2 = i;
                model->type = 0x16;
                model->variant = 0;
                model->spawn.settings.spawnSetting = 2;
                *(signed char *)&model->spawn.settings.spawnSetting3 = -23;
                model->previousPosition.x.value = 0;
                model->position.components.x.value = 0;
                model->previousPosition.y.value = 0;
                model->position.components.y.value = 0;
                model->previousPosition.z.value = 0;
                model->position.components.z.value = 0;
                model->previousRotation.pitch = 0;
                model->rotation.pitch = 0;
                model->previousRotation.heading = 0;
                model->rotation.heading = 0;
                model->previousRotation.roll = 0;
                model->rotation.roll = 0;
            }
            *scene->entitiesData.entities[31] &= ~ENTITY_VISIBLE;
            Stage03_SetEffectSchedule(scene, g_stage03EventEffectSchedule, 128);
            scene->flags &= ~EVENT_SKIP_LOCKED;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime == 190) {
                ControlEntityPools(POOLS_SPAWNED_MODELS, POOLS_REMOVE);
                for (i = 0; i < 15; i++) {
                    model = CreateStageModel();
                    if (model == 0) {
                        break;
                    }
                    model->spawn.spawnSettings = 0;
                    model->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                    model->spawnFlags |= 2;
                    model->spawn.settings.spawnSetting2 = i;
                    model->type = 0x16;
                    model->variant = 0;
                    model->spawn.settings.spawnSetting = 3;
                    *(signed char *)&model->spawn.settings.spawnSetting3 = -8;
                    model->previousPosition.x.value = 0;
                    model->position.components.x.value = 0;
                    model->previousPosition.y.value = 0;
                    model->position.components.y.value = 0;
                    model->previousPosition.z.value = 0;
                    model->position.components.z.value = 0;
                    model->previousRotation.pitch = 0;
                    model->rotation.pitch = 0;
                    model->previousRotation.heading = 0;
                    model->rotation.heading = 0;
                    model->previousRotation.roll = 0;
                    model->rotation.roll = 0;
                }
                scene->cuePhase++;
            }
            break;
        case 2:
            if (scene->cueTime == 640) {
                *scene->entitiesData.entities[31] |= ENTITY_VISIBLE;
                scene->cuePhase++;
            }
            break;
        case 3:
            if (scene->cueTime == 680) {
                ControlEntityPools(POOLS_SPAWNED_MODELS, POOLS_REMOVE);
                for (i = 0; i < 9; i++) {
                    model = CreateStageModel();
                    if (model == 0) {
                        break;
                    }
                    model->spawn.spawnSettings = 0;
                    model->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                    model->spawnFlags |= 2;
                    model->spawn.settings.spawnSetting2 = i;
                    model->type = 0x16;
                    model->variant = 0;
                    model->spawn.settings.spawnSetting = 4;
                    *(signed char *)&model->spawn.settings.spawnSetting3 = -8;
                    model->previousPosition.x.value = 0;
                    model->position.components.x.value = 0;
                    model->previousPosition.y.value = 0;
                    model->position.components.y.value = 0;
                    model->previousPosition.z.value = 0;
                    model->position.components.z.value = 0;
                    model->previousRotation.pitch = 0;
                    model->rotation.pitch = 0;
                    model->previousRotation.heading = 0;
                    model->rotation.heading = 0;
                    model->previousRotation.roll = 0;
                    model->rotation.roll = 0;
                }
                *scene->entitiesData.entities[31] &= ~ENTITY_VISIBLE;
                scene->cuePhase++;
            }
            break;
    }
    SpawnScheduledEffects(scene);
}

/* 0x800F2FC8 */
void Stage03Event_SpawnYunaAndPlayVoice(EventScene *scene)
{
    Model *model;
    int i;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_SPAWNED_MODELS, POOLS_REMOVE);
            for (i = 0; i < 4; i++) {
                model = CreateStageModel();
                if (model == 0) {
                    break;
                }
                model->spawn.spawnSettings = 0;
                model->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                model->spawnFlags |= 2;
                model->spawn.settings.spawnSetting2 = i;
                model->type = 0x16;
                model->variant = 0;
                model->spawn.settings.spawnSetting = 1;
                model->spawn.settings.spawnSetting3 = 0x10;
                model->previousPosition.x.value = 0;
                model->position.components.x.value = 0;
                model->previousPosition.y.value = 0;
                model->position.components.y.value = 0;
                model->previousPosition.z.value = 0;
                model->position.components.z.value = 0;
                model->previousRotation.pitch = 0;
                model->rotation.pitch = 0;
                model->previousRotation.heading = 0;
                model->rotation.heading = 0;
                model->previousRotation.roll = 0;
                model->rotation.roll = 0;
            }
            SpawnEventEntity(&g_stage03SlowMotionEntities.yuna);
            scene->counter = 0;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime == 90) {
                SpawnEventEntity(&g_stage03SlowMotionEntities.yunaArm);
                BeginCurrentStreamFade(8);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->cuePhase++;
            }
            break;
        case 2:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x45);
                scene->cuePhase++;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0xb);
                scene->cuePhase++;
            }
            break;
        case 4:
            if ((g_discRequestFlags & DISC_SEEKING) == 0 && g_drawBufferIndex == 0 && scene->counter >= 150) {
                QueueDiscVoiceClip(0xb);
                scene->cuePhase++;
            }
            break;
        case 5:
            if (IsCurrentStreamPlaying() != 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
                scene->counter = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
    if ((scene->flags & EVENT_PAUSED) == 0) {
        scene->counter++;
    }
}

/* 0x800F4258 */
void Stage03Event_PlayVoiceAndGoToArea1(EventScene *scene)
{
    AreaTransition *transition;
    uint8_t sceneFlags;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_AREA_UNITS, POOLS_REMOVE);
            SpawnStage03EventSnowstormOverlay(0, 0xfff);
            SpawnStage03EventStormLightning(0);
            scene->actorTimeData.data.stage03.soundStep = 3;
            scene->cuePhase++;
            return;
        case 1:
            if (scene->cueTime == 230) {
                BeginCurrentStreamFade(8);
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0x1ff, 0);
                FadeAudioChannelsToLevel(0x20, 0x1ff, 0, 0);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if (IsCurrentStreamStopped() != 0 && AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                QueueDiscFile(0x48);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0x10);
                scene->flags &= ~EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                return;
            }
            break;
        case 4:
            if ((g_discRequestFlags & DISC_SEEKING) == 0 && scene->cueTime >= 262 && g_drawBufferIndex == 0) {
                QueueDiscVoiceClip(0x10);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                return;
            }
            break;
        case 5:
            if (IsCurrentStreamPlaying() != 0 && g_drawBufferIndex == 0) {
                transition = &g_areaTransition;
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 3;
                transition->area = 1;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                sceneFlags = scene->flags;
                EVENT_RESET_CUE_PHASES(scene);
                scene->flags = sceneFlags & ~EVENT_SKIP_LOCKED;
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F3CC4 */
void Stage03Event_PlayVoiceWithEntity(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_AREA_UNITS, POOLS_REMOVE);
            SpawnStage03EventSnowstormOverlay(0, 1);
            SpawnStage03EventStormLightning(0);
            scene->actorTimeData.data.stage03.soundStep = 3;
            scene->actorTimeData.data.stage03.channelLevel = 10240;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime >= 40 && g_drawBufferIndex == 1) {
                ControlEntityPools(0xefe, POOLS_REMOVE);
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                QueueDiscVoiceClip(0xe);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if (IsCurrentStreamPlaying() != 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800EDE78 */
void FlutterEvent0D_B_Part0Cue0(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cuePhase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_FLUTTER_E_SPRINKLERS_FIXED);
            AdjustUpgradeCostMeter(-5000);
            scene->cuePhase++;
            return;
        case 1:
            if (GetMessageBoxStatus(0) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x1e;
                transition->area = 2;
                transition->posX = 312;
                transition->posY = 0;
                transition->posZ = 499;
                transition->angle = 256;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xff;
                ControlEntityPools(0xefe, POOLS_REMOVE);
                PlaySound(SOUND_SWINGING_DOOR_OPEN);
                *g_flutterEvent0DTimer = 64;
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if (--*g_flutterEvent0DTimer == 0) {
                PlaySound(SOUND_SWINGING_DOOR_SHUT);
                *g_flutterEvent0DTimer = 48;
                scene->cuePhase++;
                return;
            }
            break;
        case 4:
            if (--*g_flutterEvent0DTimer == 0) {
                PlaySound(SOUND_AQUA_BLASTER_SPRAY);
                *g_flutterEvent0DTimer = 20;
                scene->counter = 0;
                scene->cuePhase++;
                return;
            }
            break;
        case 5:
            if (--*g_flutterEvent0DTimer == 0) {
                if (++scene->counter == 7) {
                    PlaySound(SOUND_AQUA_BLASTER_STOP);
                    PlaySound(SOUND_FIRE_PUT_OUT);
                    *g_flutterEvent0DTimer = 50;
                    scene->cuePhase++;
                } else {
                    PlaySound(SOUND_AQUA_BLASTER_SPRAY);
                    *g_flutterEvent0DTimer = 20;
                }
                return;
            }
            break;
        case 6:
            if (--*g_flutterEvent0DTimer == 0) {
                scene->counter = 0;
                scene->cuePhase++;
                return;
            }
            break;
        case 7:
            if (transition->state == 0) {
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                QueueVoiceClipSeek(0xff01);
                AdvanceEventSceneCue(1);
                scene->cuePhase = 0;
            }
    }
}

/* 0x800F2DAC */
void Stage03Event_GoToArea2After240(EventScene *scene)
{
    AreaTransition *transition;
    if (scene->cueTime >= 240 && g_drawBufferIndex == 0) {
        transition = &g_areaTransition;
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 3;
        transition->area = 2;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->fadeOut = 0xff;
        transition->fadeIn = 0xff;
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800F3EBC */
void Stage03Event_LoadAndPlayVoice(EventScene *scene)
{
    uint8_t sceneFlags;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_AREA_UNITS, POOLS_REMOVE);
            SpawnStage03EventSnowstormOverlay(1, 1);
            SpawnStage03EventStormLightning(0);
            BeginCurrentStreamFade(8);
            scene->flags |= EVENT_SKIP_LOCKED;
            scene->cuePhase++;
            return;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x47);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0xf);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0 && scene->cueTime >= 150) {
                QueueDiscVoiceClip(0xf);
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

/* 0x800F28B4 */
void Stage03Event_RunSkippableTimeline(EventScene *scene)
{
    void (*cueFunction)(void *scene);
    if (scene->timeline->part != 0xff) {
        cueFunction = scene->timeline->run;
        if (cueFunction != 0) {
            cueFunction(scene);
        }
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    if (scene->part == 1) {
        Stage03Event_RunLoopingSound(scene);
    }
    AdvanceEventSceneTimeline();
}

/* 0x800F45E8 */
void SpawnStage03EventSnowstormOverlay(uint8_t variant, uint16_t setting)
{
    Unit *object = SpawnEventEntity(g_stage03EventSnowstormOverlay);
    if (object != 0) {
        object->variant = variant;
        object->spawn.values.spawnValue = setting;
    }
}

/* 0x800F4A78 */
void SpawnStage03EventStormLightning(int index)
{
    SpawnEventEntity(&g_stage03EventStormLightning[index]);
}

/* 0x800F4AAC */
void Stage03_SetEffectSchedule(EventScene *scene, EventEffectStep *schedule, uint8_t interval)
{
    scene->actorTimeData.data.stage03.schedule = schedule;
    scene->actorTimeData.data.stage03.interval = interval;
}

/* 0x800F3AB8 */
void Stage03Event_GoToArea3(EventScene *scene)
{
    AreaTransition *transition;
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime == 5) {
                ControlEntityPools(POOLS_AREA_UNITS, POOLS_REMOVE);
                SpawnStage03EventSnowstormOverlay(1, 0x4d6);
                scene->counter = 0;
            }
            if (scene->cueTime != 90) {
                break;
            }
            RemoveEventEntity(&g_stage03EventPart1Spawns[0]);
            SpawnEventEntity(&g_stage03EventPart1Spawns[11]);
            PlaySoundAlways(MUSIC_STAGE_03);
            BeginCurrentStreamFade(8);
            scene->flags |= EVENT_SKIP_LOCKED;
            scene->cuePhase++;
            break;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x46);
                scene->cuePhase++;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0xe);
                scene->flags &= ~EVENT_SKIP_LOCKED;
                scene->cuePhase++;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0 && scene->cueTime >= 150) {
                transition = &g_areaTransition;
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 3;
                transition->area = 3;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
    }
    if (scene->cueTime >= 5) {
        if ((scene->counter & 1) == 0) {
            SpawnStageUnits0F(scene, g_stage03EventCutsceneBattleEffectSpots, 4);
        }
        scene->counter++;
    }
}

/* 0x800F2D94 */
void Stage03Event_DoNothing(void *unused)
{
}

/* 0x800F2D9C */
void Stage03Event_DoNothing2(void *unused)
{
}

/* 0x800F2DA4 */
void Stage03Event_DoNothing3(void *unused)
{
}

/* 0x800F3718 */
void Stage03Event_DoNothing4(void *unused)
{
}

/* 0x800FECA4 */
/* Each time is the cue frame times 4 plus the effect variant; time 0x7FFF ends the list. */
EventEffectStep g_stage03EventEffectSchedule[10] = {
    { 468, -160, 544, 112 },  { 276, -180, 384, 272 },  { 646, -160, 468, 992 },   { 288, -180, 388, 1200 },
    { 288, -180, 388, 1600 }, { 646, -160, 468, 1792 }, { -120, -180, 468, 2240 }, { 488, -180, 268, 2800 },
    { 240, -160, 172, 2880 }, { 0, 0, 0, 0x7FFF },
};

/* 0x800FEB00 */
EventStep g_stage03EventTimeline[28] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, Stage03Event_StartSlowMotionAndGoToArea1),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, Stage03Event_EndSlowMotionAndPlayVoice),
    EVENT_STEP(0, 2, 630, Stage03Event_ShiftModelOnCues),
    EVENT_STEP(0, 3, 80, Stage03Event_DoNothing),
    EVENT_STEP(0, 4, 100, Stage03Event_DoNothing2),
    EVENT_STEP(0, 5, 240, Stage03Event_DoNothing3),
    EVENT_STEP(0, 6, EVENT_UNTIL_TOLD, Stage03Event_GoToArea2After240),
    EVENT_STEP(1, 0, 730, Stage03Event_SlowMotionEffects),
    EVENT_STEP(1, 1, EVENT_UNTIL_TOLD, Stage03Event_SpawnYunaAndPlayVoice),
    EVENT_STEP(1, 2, 760, Stage03Event_CreateTwelveModels),
    EVENT_STEP(1, 3, EVENT_UNTIL_TOLD, Stage03Event_ShowEntityAndWait),
    EVENT_STEP(1, 4, 120, Stage03Event_CreateTenModels),
    EVENT_STEP(1, 5, 200, Stage03Event_RemoveModelsAndShowEntity),
    EVENT_STEP(1, 6, 140, Stage03Event_DoNothing4),
    EVENT_STEP(1, 7, 710, Stage03Event_BreakMapAndShake),
    EVENT_STEP(1, 8, 120, Stage03Event_SpawnUnits0FEvery4Frames),
    EVENT_STEP(1, 9, EVENT_UNTIL_TOLD, Stage03Event_GoToArea3),
    EVENT_STEP(1, 10, EVENT_UNTIL_TOLD, Stage03Event_PlayVoiceWithEntity),
    EVENT_STEP(1, 11, EVENT_UNTIL_TOLD, Stage03Event_GoToArea4),
    EVENT_STEP(1, 12, EVENT_UNTIL_TOLD, Stage03Event_LoadAndPlayVoice),
    EVENT_STEP(1, 13, EVENT_UNTIL_TOLD, Stage03Event_GoToArea2After100),
    EVENT_STEP(1, 14, EVENT_UNTIL_TOLD, Stage03Event_ShowEntityThenGoToArea4),
    EVENT_STEP(1, 15, EVENT_UNTIL_TOLD, Stage03Event_SpawnObjectAndGoToArea2),
    EVENT_STEP(1, 16, EVENT_UNTIL_TOLD, Stage03Event_PlayVoiceAndGoToArea1),
    EVENT_STEP(2, 0, 900, Stage03Event_RemoveEntitiesAndSwapModels),
    EVENT_STEP(2, 1, EVENT_UNTIL_TOLD, Stage03Event_GoToArea0After230),
    EVENT_STEP(2, 2, EVENT_UNTIL_TOLD, Stage03Event_FadeOutToBlack),
    EVENT_END,
};

/* 0x800F48C4 */
void SetQuadCornerOrientation(int quadIndex)
{
    TextureValueAnimation *quad = &g_animatedValueSequences[quadIndex];
    TileDrawWork *work = g_mapTileWork;

    *(uint32_t *)&work->uv[4] = *(uint32_t *)&quad->tbl[*quad->seq & 0xff];
    *(uint32_t *)&work->splitCorners = g_tileCornerOrders[quad->flags & 7].word;
    *(uint16_t *)((uintptr_t)polygonUvs + (g_tileSplitCornerIndex(0) << 1)) = g_tilePolygonUvs[4];
    *(uint16_t *)((uintptr_t)polygonUvs + (g_tileSplitCornerIndex(3) << 1)) = g_tilePolygonUvs[5];
    if ((quad->flags & 4) != 0) {
        if ((quad->flags & 1) != 0) {
            polygonUvBytes[1][0] = polygonUvBytes[0][0];
            polygonUvBytes[1][1] = polygonUvBytes[3][1];
            polygonUvBytes[2][0] = polygonUvBytes[3][0];
            polygonUvBytes[2][1] = polygonUvBytes[0][1];
        } else {
            polygonUvBytes[0][0] = polygonUvBytes[2][0];
            polygonUvBytes[0][1] = polygonUvBytes[1][1];
            polygonUvBytes[3][0] = polygonUvBytes[1][0];
            polygonUvBytes[3][1] = polygonUvBytes[2][1];
        }
    } else {
        if ((quad->flags & 1) != 0) {
            polygonUvBytes[0][0] = polygonUvBytes[1][0];
            polygonUvBytes[0][1] = polygonUvBytes[2][1];
            polygonUvBytes[3][0] = polygonUvBytes[2][0];
            polygonUvBytes[3][1] = polygonUvBytes[1][1];
        } else {
            polygonUvBytes[1][0] = polygonUvBytes[3][0];
            polygonUvBytes[1][1] = polygonUvBytes[0][1];
            polygonUvBytes[2][0] = polygonUvBytes[0][0];
            polygonUvBytes[2][1] = polygonUvBytes[3][1];
        }
    }
    quad->out[0] = ((uint32_t *)work->uv)[0];
    quad->out[1] = ((uint32_t *)work->uv)[1];
}

/* 0x800F2CD0 */
void Stage03Event_ShiftModelOnCues(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime == 160) {
                scene->entitiesData.bodies[5]->position.components.x.parts.units -= 48;
                scene->cuePhase++;
            }
            break;
        case 1:
            if (scene->cueTime == 365) {
                SetQuadCornerOrientation(1);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 515) {
                SetQuadCornerOrientation(3);
                scene->cuePhase++;
                return;
            }
            break;
    }
}

/* 0x800F3A3C */
void Stage03Event_SpawnUnits0FEvery4Frames(EventScene *scene)
{
    if (scene->cueTime == 0) {
        ControlEntityPools(POOLS_AREA_UNITS, POOLS_REMOVE);
        SpawnStage03EventSnowstormOverlay(1, 0xfff);
        scene->counter = 0;
    }
    if ((scene->counter & 3) == 0) {
        SpawnStageUnits0F(scene, g_stage03EventCutsceneBattleEffectSpotsEvery4Frames, 4);
    }
    scene->counter++;
}

/* 0x800F455C */
void Stage03Event_FadeOutToBlack(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime == 130) {
                scene->cuePhase++;
                scene->flags |= EVENT_SKIP_LOCKED;
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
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
}

/* 0x800F2A84 */
void Stage03Event_StartSlowMotionAndGoToArea1(EventScene *scene)
{
    AreaTransition *transition;
    uint8_t sceneFlags;
    switch (scene->cuePhase) {
        case 0:
            g_playerFlags &= ~ENTITY_ACTIVE;
            PlaySound(SOUND_SLOW_MOTION_START);
            scene->actorTimeData.data.stage03.slowMotion = 1;
            scene->flags &= ~EVENT_SKIP_LOCKED;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime == 112) {
                FadeAudioChannelsToLevel(0x20, 0x7ff, 0, 0);
            }
            if (scene->cueTime == 120) {
                transition = &g_areaTransition;
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 3;
                transition->area = 1;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                sceneFlags = scene->flags;
                EVENT_RESET_CUE_PHASES(scene);
                scene->flags = sceneFlags | EVENT_SKIP_LOCKED;
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F4088 */
void Stage03Event_ShowEntityThenGoToArea4(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_AREA_UNITS, POOLS_REMOVE);
            SpawnStage03EventSnowstormOverlay(1, 0xfff);
            SpawnStage03EventStormLightning(0);
            scene->actorTimeData.data.stage03.soundStep = 3;
            scene->actorTimeData.data.stage03.channelLevel = 0x1fff;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime == 140) {
                AreaTransition *transition = &g_areaTransition;
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 3;
                transition->area = 4;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F4174 */
void Stage03Event_SpawnObjectAndGoToArea2(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_AREA_UNITS, POOLS_REMOVE);
            SpawnStage03EventSnowstormOverlay(1, 1);
            SpawnStage03EventStormLightning(0);
            scene->actorTimeData.data.stage03.soundStep = 4;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime == 230) {
                AreaTransition *transition = &g_areaTransition;
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 3;
                transition->area = 2;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F3558 */
void Stage03Event_CreateTenModels(EventScene *scene)
{
    int i;
    Model *model;
    switch (scene->cuePhase) {
        case 2:
            break;
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            g_modelBufferIndex ^= 1;
            SelectActorRenderBuffer();
            SpawnStage03EventSnowstormOverlay(1, 0xfff);
            SpawnStage03EventStormLightning(0);
            for (i = 0; i < 10; i++) {
                model = CreateStageModel();
                if (model == 0) {
                    break;
                }
                model->spawn.spawnSettings = 0;
                model->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                model->spawnFlags |= 2;
                model->spawn.settings.spawnSetting2 = (char)i;
                model->type = 0x16;
                model->variant = 0;
                model->spawn.settings.spawnSetting = 5;
                model->spawn.settings.spawnSetting3 = 10;
                model->previousPosition.x.value = 0;
                model->position.components.x.value = 0;
                model->previousPosition.y.value = 0;
                model->position.components.y.value = 0;
                model->previousPosition.z.value = 0;
                model->position.components.z.value = 0;
                model->previousRotation.pitch = 0;
                model->rotation.pitch = 0;
                model->previousRotation.heading = 0;
                model->rotation.heading = 0;
                model->previousRotation.roll = 0;
                model->rotation.roll = 0;
            }
            g_ticksPerFrame = 3;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime == 20) {
                g_ticksPerFrame = 2;
                *scene->entitiesData.entities[31] &= ~ENTITY_VISIBLE;
                scene->cuePhase++;
                return;
            }
            break;
    }
}

/* 0x800F3DF0 */
void Stage03Event_GoToArea4(EventScene *scene)
{
    AreaTransition *transition;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_AREA_UNITS, POOLS_REMOVE);
            SpawnStage03EventSnowstormOverlay(0, 1);
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime == 300) {
                g_areaTransition.state = -1;
                transition = &g_areaTransition;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 3;
                transition->area = 4;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F4004 */
void Stage03Event_GoToArea2After100(EventScene *scene)
{
    AreaTransition *transition;
    uint8_t sceneFlags;
    if (scene->cueTime == 100) {
        g_areaTransition.state = -1;
        transition = &g_areaTransition;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 3;
        transition->area = 2;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->fadeOut = 0xff;
        transition->fadeIn = 0xff;
        sceneFlags = scene->flags;
        EVENT_RESET_CUE_PHASES(scene);
        scene->flags = sceneFlags & ~EVENT_SKIP_LOCKED;
        AdvanceEventSceneCue(1);
    }
}

/* 0x800F446C */
void Stage03Event_RemoveEntitiesAndSwapModels(EventScene *scene)
{
    if (scene->cuePhase == 0) {
        ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
        g_modelBufferIndex ^= 1;
        SelectActorRenderBuffer();
        SetQuadCornerOrientation(2);
        scene->cuePhase++;
    }
}

/* 0x800F44DC */
void Stage03Event_GoToArea0After230(EventScene *scene)
{
    AreaTransition *transition;
    uint8_t sceneFlags;
    if (scene->cueTime == 230) {
        g_areaTransition.state = -1;
        transition = &g_areaTransition;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 3;
        transition->area = 0;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->fadeOut = 0xff;
        transition->fadeIn = 0xff;
        sceneFlags = scene->flags;
        EVENT_RESET_CUE_PHASES(scene);
        scene->flags = sceneFlags & ~EVENT_SKIP_LOCKED;
        AdvanceEventSceneCue(1);
    }
}

/* 0x800F2E3C */
void Stage03Event_SlowMotionEffects(EventScene *scene)
{
    Model *model;
    int i;
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            g_modelBufferIndex ^= 1;
            SelectActorRenderBuffer();
            SpawnEventEntity(&g_stage03SlowMotionEntities.bluecher);
            SpawnEventEntity(&g_stage03SlowMotionEntities.barrell);
            SpawnEventEntity(&g_stage03SlowMotionEntities.sailorRight);
            SpawnEventEntity(&g_stage03SlowMotionEntities.sailorLeft);
            SpawnEventEntity(&g_stage03SlowMotionEntities.microphone1);
            SpawnEventEntity(&g_stage03SlowMotionEntities.microphone2);
            SpawnEventEntity(&g_stage03SlowMotionEntities.microphone3);
            SpawnStage03EventSnowstormOverlay(1, 0xfff);
            SpawnStage03EventStormLightning(0);
            for (i = 0; i < 15; i++) {
                model = CreateStageModel();
                if (model == 0) {
                    break;
                }
                model->spawn.spawnSettings = 0;
                model->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                model->spawnFlags |= 2;
                model->spawn.settings.spawnSetting2 = (char)i;
                model->type = 0x16;
                model->variant = 0;
                model->spawn.settings.spawnSetting = 0;
                model->spawn.settings.spawnSetting3 = 0;
                model->previousPosition.x.value = 0;
                model->position.components.x.value = 0;
                model->previousPosition.y.value = 0;
                model->position.components.y.value = 0;
                model->previousPosition.z.value = 0;
                model->position.components.z.value = 0;
                model->previousRotation.pitch = 0;
                model->rotation.pitch = 0;
                model->previousRotation.heading = 0;
                model->rotation.heading = 0;
                model->previousRotation.roll = 0;
                model->rotation.roll = 0;
            }
            Stage03_SetEffectSchedule(scene, g_stage03EventSlowMotionSchedule, 64);
            break;
        case 320:
            g_ticksPerFrame = 3;
            break;
        case 470:
            g_ticksPerFrame = 2;
            break;
    }
    SpawnScheduledEffects(scene);
}

/* 0x800FEC2C */
/* Each time is the cue frame times 4 plus the effect variant; time 0x7FFF ends the list. The third and 13th rows
   have their values shifted one field to the left, so their time is 0 and they never spawn. */
EventEffectStep g_stage03EventSlowMotionSchedule[15] = {
    { -40, -340, 1400, 114 }, { -48, -380, 1400, 242 },  { -300, 1400, 322, 0 },    { -32, -380, 1400, 434 },
    { -40, -340, 1400, 962 }, { -48, -380, 1400, 994 },  { 20, -380, 1400, 1042 },  { 0, -220, 500, 1362 },
    { 256, -230, 800, 1442 }, { 256, -220, 500, 1682 },  { -40, -380, 1592, 2002 }, { -48, -400, 1592, 2242 },
    { -370, 1592, 2402, 0 },  { -32, -380, 1592, 2562 }, { 0, 0, 0, 0x7FFF },
};

/* 0x800F4630 */
void SpawnStageUnits0F(EventScene *scene, SwirlPoint *points, int spawnCount)
{
    int i;
    int32_t liveCount;
    Unit *unit;
    SwirlPoint *to;
    SwirlPoint *from;
    int fromWeight;
    int toWeight;
    for (i = 0, liveCount = 0; i < 64; i++) {
        if (g_unitLiveMask[i >> 5] & POOL_SLOT_BIT(i & 0x1f)) {
            liveCount++;
        }
    }
    for (i = 0; i < spawnCount; i++) {
        if (liveCount >= 60) {
            break;
        }
        unit = CreateStageUnit();
        if (unit != 0) {
            unit->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
            unit->type = 0xF;
            unit->spawnFlags |= SPAWN_LATE_UPDATE;
            unit->variant = 1;
            from = points + ((i + scene->counter) & 3);
            to = points + ((i + scene->counter + 1) & 3);
            fromWeight = g_sinTable64[(scene->counter + i * 16) & 0x3f] >> 4;
            toWeight = 256 - fromWeight;
            unit->position.x = (from->x * fromWeight + to->x * toWeight) >> 8;
            unit->position.y = (from->y * fromWeight + to->y * toWeight) >> 8;
            unit->position.z = (from->z * fromWeight + to->z * toWeight) >> 8;
            unit->extra.size = (g_cosTable64[(scene->counter + i * 16) & 0x3f] >> 8) + 384;
            unit->spawn.settings.spawnSetting = (g_sinTable64[(scene->counter - (i << 4)) & 0x3f] >> 9) + from->w;
            unit->spawn.settings.spawnSetting2 = (g_sinTable64[(scene->counter + i * 16) & 0x3f] >> 8) + 0x40;
            unit->spawn.settings.spawnSetting3 = 0;
            unit->spawn.settings.spawnSetting4 = (g_cosTable64[(scene->counter - (i << 4)) & 0x3f] >> 10) + 0x10;
            liveCount++;
        }
    }
}
