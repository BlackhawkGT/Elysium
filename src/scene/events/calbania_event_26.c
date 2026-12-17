#include "area_transition.h"
#include "player_struct.h"
#include "player_views.h"
#include "drache_ships.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "calbania_event_26_steps.h"
#include "event_scene_views.h"
#include "scene_functions.h"
#include "menus.h"
#include "message_functions.h"
#include "render_functions.h"
#include "calbania_battle_scene.h"
#include "entity_allocators.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_state_words.h"
#include "main_tables.h"
#include "main_task_switch.h"
#include "main_video_task.h"

/* 0x800FF1A8 */
void MovePlayerBackToFloor(void)
{
    EntityBody *player = (EntityBody *)&g_player;
    MoveEntityLocal(player, 0, 0, -240);
    player->position.components.y.parts.units = GetEntityFloorHeight(player);
}

/* 0x800FEC84 */
void CalbaniaEvent26_EnterBaseOrGameOver(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            scene->phase++;
            if (g_screenFadeDirection == 0 && scene->actorTimeData.data.calbania26.whiteOut == 0) {
                StartScreenFade(FADE_OUT_TO_WHITE_SLOW, 1);
                scene->actorTimeData.data.calbania26.whiteOut = 1;
            }
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                BeginCurrentStreamFade(8);
            }
        case 1:
            result = IsCurrentStreamStopped();
            if (result != 0 && g_screenFadeDirection == 0) {
                scene->phase++;
                ControlEntityPools(0xefe, POOLS_REMOVE);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                return;
            }
            MoveEntityLocal((struct EntityBody *)&g_player, 0, 0, -240);
            player->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)player);
            AdvanceEventSceneTimeline();
            return;
        case 2:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_DOOR_CARD_KEY_1) == 0) {
                if (g_screenFadeDirection == 0) {
                    scene->phase++;
                    StartScreenFade(FADE_OUT_TO_BLACK, 1);
                }
            } else {
                scene->phase++;
            }
            break;
        case 3:
            if (g_screenFadeDirection == 0) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
                FinishEventScene();
                result = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_DOOR_CARD_KEY_1);
                if (result == 0) {
                    g_mainFlowStateAll = 0x10005;
                    RestartCurrentTask(MainFlowTaskLoop);
                    return;
                }
                ClearGameFlag(FLAG_GLYDES_BASE_A_AREA0_VISITED);
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x20;
                transition->area = 0;
                transition->posX = -1308;
                transition->posY = -640;
                transition->posZ = 1824;
                transition->angle = 0;
                transition->fadeIn = 0x12;
                transition->fadeOut = 2;
            }
    }
}

/* 0x800FE9C4 */
void PlayCalbaniaEvent26(EventScene *scene)
{
    g_calbaniaEvent26Steps[scene->step](scene);
    if (scene->actorTimeData.data.calbania26.whiteOut == 1 && g_screenFadeDirection == 0) {
        scene->actorTimeData.data.calbania26.whiteOut = 0xff;
    }
    if (scene->actorTimeData.data.calbania26.whiteOut == 0xff) {
        EmitSolidColorPrimitive();
    }
}

/* 0x800FEC0C */
void CalbaniaEvent26_RunSkippableTimeline(EventScene *scene)
{
    if (scene->timeline->part != 0xff) {
        scene->timeline->run(scene);
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
}

/* 0x800FEEEC */
void CalbaniaEvent26_WalkThroughExplosions(EventScene *scene)
{
    Player *player = &g_player;
    Model *model;
    uint32_t i;
    uint32_t spotIndex;
    MoveEntityLocal((struct EntityBody *)&g_player, 0, 0, -240);
    player->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)player);
    switch (scene->cueTime) {
        case 60:
            for (i = 0; i < 6; i++) {
                model = CreateCommonModel();
                if (model != 0) {
                    spotIndex = i << 2;
                    model->flags = ENTITY_ACTIVE;
                    model->type = 8;
                    model->variant = 0;
                    model->spawnFlags |= 2;
                    model->position.components.x.parts.units = ((uint16_t *)g_calbaniaEvent26ExplosionSpots)[spotIndex];
                    spotIndex++;
                    model->position.components.y.parts.units = ((uint16_t *)g_calbaniaEvent26ExplosionSpots)[spotIndex];
                    spotIndex++;
                    model->position.components.z.parts.units = ((uint16_t *)g_calbaniaEvent26ExplosionSpots)[spotIndex];
                    model->spawn.values.spawnValue = 700;
                    model->spawn.values.spawnValue2 = 500;
                }
            }
            break;
        case 90:
            CalbaniaEvent26_SpawnExplosion(0);
            CalbaniaEvent26_SpawnSmoke(0);
            CalbaniaEvent26_SpawnSmoke(1);
            CalbaniaEvent26_SpawnSmoke(2);
            CalbaniaEvent26_SpawnSmoke(3);
            CalbaniaEvent26_SpawnSmoke(4);
            CalbaniaEvent26_SpawnSmoke(5);
            CalbaniaEvent26_SpawnSmoke(6);
            StartCameraShake(CAMERA_SHAKE_FORCE, 2048, 128);
            break;
        case 110:
            CalbaniaEvent26_SpawnExplosion(1);
            CalbaniaEvent26_SpawnExplosion(7);
            StartCameraShake(CAMERA_SHAKE_FORCE, 2048, 64);
            break;
        case 120:
            CalbaniaEvent26_SpawnExplosion(2);
            CalbaniaEvent26_SpawnExplosion(8);
            StartCameraShake(CAMERA_SHAKE_FORCE, 2048, 64);
            break;
        case 125:
            CalbaniaEvent26_SpawnExplosion(3);
            CalbaniaEvent26_SpawnExplosion(9);
            StartCameraShake(CAMERA_SHAKE_FORCE, 2048, 64);
            break;
        case 130:
            CalbaniaEvent26_SpawnExplosion(4);
            CalbaniaEvent26_SpawnExplosion(10);
            StartCameraShake(CAMERA_SHAKE_FORCE, 2048, 64);
            break;
        case 135:
            CalbaniaEvent26_SpawnExplosion(5);
            CalbaniaEvent26_SpawnExplosion(11);
            StartCameraShake(CAMERA_SHAKE_FORCE, 2048, 64);
            break;
        case 150:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_DOOR_CARD_KEY_1) == 0) {
                StartScreenFade(FADE_OUT_TO_WHITE_SLOW, 0);
                scene->actorTimeData.data.calbania26.whiteOut = 1;
            }
            CalbaniaEvent26_SpawnExplosion(12);
            StartCameraShake(CAMERA_SHAKE_FORCE, 2048, 128);
            break;
        case 160:
            CalbaniaEvent26_SpawnExplosion(13);
            StartCameraShake(CAMERA_SHAKE_FORCE, 2048, 128);
            break;
        case 165:
            CalbaniaEvent26_SpawnExplosion(14);
            StartCameraShake(CAMERA_SHAKE_FORCE, 2048, 128);
            break;
    }
}

/* 0x800FF1EC */
void CalbaniaEvent26_SpawnExplosion(int spot)
{
    Model *model;
    uint8_t unused[8]; /* Dead code - this stack space is never used. */
    spot <<= 2;
    model = CreateCommonModel();
    if (model != 0) {
        model->flags = ENTITY_ACTIVE;
        model->type = 7;
        model->variant = 0;
        model->spawnFlags |= 1;
        model->position.components.x.parts.units = ((uint16_t *)g_calbaniaEvent26ExplosionSpots)[spot++];
        model->position.components.y.parts.units = ((uint16_t *)g_calbaniaEvent26ExplosionSpots)[spot++];
        model->position.components.z.parts.units = ((uint16_t *)g_calbaniaEvent26ExplosionSpots)[spot++];
        model->spawn.values.spawnValue = ((uint16_t *)g_calbaniaEvent26ExplosionSpots)[spot];
        model->spawn.values.spawnValue2 = 0;
    }
    StartVibration(0x201, 0x208b0);
}

/* 0x800FF2A0 */
void CalbaniaEvent26_SpawnSmoke(int spot)
{
    uint8_t unused[8]; /* Dead code - this stack space is never used. */
    Model *model;
    int i;
    i = spot * 3;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = ENTITY_ACTIVE;
        model->type = 3;
        model->variant = 0x13;
        model->spawnFlags |= 2;
        model->position.components.x.parts.units = g_calbaniaEvent26StageModelSpots[i];
        i++;
        model->position.components.y.parts.units = g_calbaniaEvent26StageModelSpots[i];
        i++;
        model->position.components.z.parts.units = g_calbaniaEvent26StageModelSpots[i];
        model->spawn.spawnSettings = 0;
    }
}
