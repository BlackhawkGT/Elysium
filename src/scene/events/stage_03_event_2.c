#include "area_transition.h"
#include "angles.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocation_views.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "entity_views.h"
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
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "shop_tables.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "title_screen.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_development_weapon_list.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_units.h"
#include "stage_03_slow_motion_spawns.h"
#include "sound_names.h"
#include "main_resource_update_values.h"
#include "main_video_task.h"
void SpawnScheduledEffects();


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
