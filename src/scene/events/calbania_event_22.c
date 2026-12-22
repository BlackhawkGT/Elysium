#include "angles.h"
#include "audio_functions.h"
#include "calbania_event_22_data.h"
#include "camera.h"
#include "controller.h"
#include "drache_ships.h"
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
#include "game_player_status.h"
#include "item_ids.h"
#include "items.h"
#include "main_calls.h"
#include "main_disc.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_tables.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_effects.h"
#include "scene_functions.h"
#include "ps1_libc.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800FFFA4 */
void CalbaniaEvent22_RunExplosionSchedule(EventScene *scene)
{
    uint32_t i;
    if (scene->cuePhase == 0 && CalbaniaEvent22_RunSpawnSchedule() < 0) {
        scene->cuePhase++;
        for (i = 0; i < (uint32_t)g_calbaniaEvent22StageModelCount; i++) {
            g_calbaniaEvent22StageModels[i]->step = 2;
        }
        SetMapPieceState(g_mapCells[g_mapCellCountX * (65 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (67 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (69 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (67 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (69 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (69 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
    }
    if (scene->cueTime == 300) {
        StopSoundEffects();
        ControlEntityPools(0xfbe, POOLS_REMOVE);
    }
}

/* 0x800FFB1C */
void CalbaniaEvent22_StartAndHidePlayer(EventScene *scene)
{
    uint8_t flags;
    uint8_t *playerFlags = &g_playerFlags;
    switch (scene->phase) {
        case 0:
            scene->phase = 1;
            scene->flags |= EVENT_SKIP_LOCKED;
            ResetSceneViewState();
            BeginEventSceneTimeline(g_calbaniaEvent22Commands[g_currentArea],
                                    g_calbaniaEvent22Timelines[g_currentArea]);
            AdvanceEventSceneTimeline();
            *playerFlags &= ~(ENTITY_ACTIVE | ENTITY_VISIBLE);
            ControlEntityPools(0xfbe, POOLS_REMOVE);
            ControlEntityPools(POOLS_GROUP1_MODELS, POOLS_TOGGLE_DRAW | POOLS_TOGGLE_UPDATE);
        case 1:
            scene->phase++;
            break;
        case 2:
            flags = scene->flags;
            EVENT_START_STEP(scene, 1);
            scene->flags = flags & ~EVENT_SKIP_LOCKED;
            return;
    }
}

/* 0x80100230 */
int CalbaniaEvent22_RunSpawnSchedule(void)
{
    int value;
    int index;
    Model *model;
    Actor *actor;
    uint16_t x, y, z;
    value = g_calbaniaEvent22Timer++;
    index = g_calbaniaEvent22ScheduleStep * 3;
    if (g_calbaniaEvent22Schedule[index++] <= value) {
        g_calbaniaEvent22ScheduleStep++;
        switch (g_calbaniaEvent22Schedule[index++]) {
            case 0:
                index = g_calbaniaEvent22Schedule[index];
                index *= 5;
                model = CreateCommonModel();
                if (model != 0) {
                    model->flags = ENTITY_ACTIVE;
                    model->type = 8;
                    model->variant = 0;
                    model->spawnFlags |= 2;
                    model->position.components.x.parts.units = g_calbaniaEvent22ItemPickupSpots[index++];
                    model->position.components.y.parts.units = g_calbaniaEvent22ItemPickupSpots[index++];
                    model->position.components.z.parts.units = g_calbaniaEvent22ItemPickupSpots[index++];
                    model->spawn.values.spawnValue = g_calbaniaEvent22ItemPickupSpots[index++];
                    model->spawn.values.spawnValue2 = g_calbaniaEvent22ItemPickupSpots[index];
                }
                break;
            case 1:
                index = g_calbaniaEvent22Schedule[index];
                index *= 6;
                model = CreateCommonModel();
                if (model != 0) {
                    model->flags = ENTITY_ACTIVE;
                    model->type = 7;
                    model->variant = 0;
                    model->spawnFlags |= 1;
                    x = g_calbaniaEvent22ExplosionSpots[index++];
                    model->position.components.x.parts.units = x;
                    y = g_calbaniaEvent22ExplosionSpots[index++];
                    model->position.components.y.parts.units = y;
                    z = g_calbaniaEvent22ExplosionSpots[index++];
                    model->position.components.z.parts.units = z;
                    model->spawn.values.spawnValue = g_calbaniaEvent22ExplosionSpots[index++];
                    /* The heading is read from the item spots table at the explosion index. */
                    value = g_calbaniaEvent22ItemPickupSpots[index++];
                    model->spawn.values.spawnValue2 = g_calbaniaEvent22ExplosionSpots[index];
                    if (value > 0 && (rand() & 3) == 0) {
                        actor = CreateActor();
                        if (actor != 0) {
                            actor->spawnFlags |= 2;
                            actor->flags = ENTITY_ACTIVE;
                            actor->type = 0x2d;
                            actor->subtype = 0;
                            actor->variant = 1;
                            actor->position.components.x.parts.units = x;
                            actor->position.components.y.parts.units = y;
                            actor->position.components.z.parts.units = z;
                            actor->rotation.pitch = 0;
                            actor->rotation.heading = value;
                            actor->rotation.roll = 0;
                            actor->spawn.settings.spawnSetting = 0;
                            actor->velocity.z = -960;
                            actor->velocity.x = 0;
                            actor->velocity.y = 0;
                        }
                    }
                }
                break;
            case 2:
                index = g_calbaniaEvent22Schedule[index];
                index *= 7;
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = ENTITY_ACTIVE;
                    model->type = 3;
                    value = g_calbaniaEvent22StageModelSpots[index++];
                    model->variant = value & 0x7f;
                    model->spawnFlags |= 2;
                    model->position.components.x.parts.units = g_calbaniaEvent22StageModelSpots[index++];
                    model->position.components.y.parts.units = g_calbaniaEvent22StageModelSpots[index++];
                    model->position.components.z.parts.units = g_calbaniaEvent22StageModelSpots[index++];
                    model->spawn.settings.spawnSetting = g_calbaniaEvent22StageModelSpots[index++];
                    model->spawn.settings.spawnSetting2 = g_calbaniaEvent22StageModelSpots[index++];
                    model->spawn.values.spawnValue2 = g_calbaniaEvent22StageModelSpots[index];
                    if (!(value & 0x80)) {
                        g_calbaniaEvent22StageModels[g_calbaniaEvent22StageModelCount++] = model;
                    }
                }
                break;
            case 3:
                y = -64;
                for (value = 0; value < 5; value++) {
                    x = -1600;
                    z = 1968;
                    for (index = 0; index < 7; index++) {
                        model = CreateStageModel();
                        if (model != 0) {
                            model->flags = ENTITY_ACTIVE;
                            model->type = 3;
                            model->variant = rand() % 3 + 0xc;
                            model->spawnFlags |= 2;
                            model->position.components.x.parts.units = (rand() & 0x1f) + x - 64;
                            model->position.components.y.parts.units = (rand() & 0x1f) + y - 64;
                            model->position.components.z.parts.units = (rand() & 0x1f) + z - 64;
                            model->spawn.settings.spawnSetting = 0;
                            model->spawn.settings.spawnSetting2 = 0;
                            model->spawn.values.spawnValue2 = 8;
                        }
                        x += 144;
                        z += 96;
                    }
                    y -= 176;
                }
                break;
            default:
                return -1;
        }
    }
    return 0;
}

/* 0x800FFCA0 */
void CalbaniaEvent22_ChangeMapPiecesAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    int streamStatus;
    switch (scene->phase) {
        case 0:
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 2047, 0);
            streamStatus = IsCurrentStreamPlaying();
            if (streamStatus != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            break;
        case 1:
            streamStatus = IsCurrentStreamStopped();
            if (streamStatus != 0 && g_screenFadeDirection == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((scene->flags & EVENT_SKIPPED) != 0) {
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            }
            player->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
            player->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)player);
            ControlEntityPools(0xfbe, POOLS_REMOVE);
            ControlEntityPools(POOLS_GROUP1_MODELS, POOLS_ENABLE_DRAW | POOLS_ENABLE_UPDATE);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (65 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (67 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (69 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (67 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (69 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (69 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            FinishEventScene();
            break;
    }
}
