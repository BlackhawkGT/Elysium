#include "angles.h"
#include "area_camera.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "entity_variant_dispatch.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_resource_bits.h"
#include "map_piece.h"
#include "map_streams.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "nino_stage_loading.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "ship_dock_work.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "zimmerman_glyde_gun.h"

/* 0x800E7B34 */
int NinoShipDock_PlayBannerDialogue(StageEventState *state)
{
    switch (state->subStep) {
        case 0:
            ShowMissionBanner(84, 48, 1);
            BeginDialogueAtPosition(0, 0, 8, 0, MESSAGE_NINO_SHIP_DOCK_MISSION);
            state->subStep++;
            break;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_TOGGLE_UPDATE);
            state->subStep++;
            break;
        case 2:
            if (g_dialogueEvent.active == 0) {
                state->subStep++;
                HideMissionBanner();
                g_playerControlLock = 0;
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_ENABLE_UPDATE);
                return 1;
            }
            break;
        case 3:
            return 1;
    }
    return 0;
}

/* 0x800E77F8 */
void UpdateNinoShipDock_FlyingShipDock_Story6(StageEventState *state)
{
    unsigned step = state->step;
    switch (step) {
        case 0:
            SetGameFlag(FLAG_ALL_DOORS_LOCKED);
            if (!IsGameFlagSet(FLAG_NINO_SHIP_DOCK_SCENE_3E_SEEN)) {
                StartEventScene(EVENT_SCENE_NINO_3E);
                SetGameFlag(FLAG_NINO_SHIP_DOCK_SCENE_3E_SEEN);
                STAGE_EVENT_SET_STEP(state, 1);
                return;
            }
            if (!IsGameFlagSet(FLAG_NINO_SHIP_DOCK_SCENE_3D_SEEN) && !g_dialogueEvent.active) {
                PlaySoundAlways(MUSIC_NINO_ISLAND_DEFENSE_PLATFORM);
                StartEventScene(EVENT_SCENE_NINO_3D);
                SetGameFlag(FLAG_NINO_SHIP_DOCK_SCENE_3D_SEEN);
                STAGE_EVENT_SET_STEP(state, 2);
            }
            break;
        case 1:
            break;
        case 2:
            if (!g_eventSceneFlags && NinoShipDock_PlayBannerDialogue(state)) {
                state->step = 3;
                return;
            }
            break;
        case 3:
            if (IsGameFlagSet(FLAG_NINO_SHIP_DOCK_BATTLE_WON) && !g_dialogueEvent.active) {
                StartEventScene(EVENT_SCENE_NINO_36);
                ClearGameFlag(FLAG_PARABOLA_GUN_DESTROYED);
                STAGE_EVENT_SET_STEP(state, 4);
                return;
            }
            if (IsGameFlagSet(FLAG_PARABOLA_GUN_DESTROYED)) {
                BeginDialogueAtPosition(0, 0, 11, 0, MESSAGE_NINO_SHIP_DOCK_WARP_TO_STAGE_46);
                STAGE_EVENT_SET_STEP(state, 4);
                return;
            }
            break;
        case 4:
            break;
    }
}

/* 0x800FA6B0 */
void NinoShipDockSpawner_Variant3(SmallEntity *self)
{
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(self);
    SmallEntity *message;
    if (self->step == 0) {
        switch (self->phase) {
            case 0:
                data->extra.timer = 900;
                self->phase = 1;
                /* fall through */
            case 1:
                if (--data->extra.timer == 0) {
                    SetGameFlag(0x682);
                    self->phase = 2;
                }
                /* fall through */
            case 2:
                if (IsGameFlagSet(FLAG_MUTTI_SECOND_PHASE_STARTED)) {
                    self->phase = 3;
                }
                break;
            case 3:
                data->extra.timer = 450;
                self->phase = 4;
                /* fall through */
            case 4:
                if (--data->extra.timer == 0) {
                    SetGameFlag(0x683);
                    self->phase = 5;
                }
        }
        if (IsStageFlagSet(STAGE_FLAG_NINO_SHIP_DOCK_MUTTI_WRECK_GONE)) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    } else {
        if (self->phase == 0) {
            data->extra.timer = 45;
            self->phase = 1;
        }
        if (--data->extra.timer == 0) {
            SetGameFlag(FLAG_NINO_SHIP_DOCK_BATTLE_WON);
        }
    }
    if (data->timer2Data.timer2 != 0 && --data->timer2Data.timer2 == 0 && (message = CreateSmallEntity()) != 0) {
        message->flags = ENTITY_ACTIVE;
        message->type = 0x1b;
        message->variant = 0;
        message->spawn.values.spawnValue = 0x24;
        message->spawn.settings.spawnSetting3 = 0x7f;
        message->extra.gameFlag = -1;
    }
}

/* 0x800E79AC */
void UpdateNinoShipDock_FlyingShipDock_Story9(StageEventState *state)
{
    int step = state->step;
    switch (step) {
        case 2:
            return;
        case 0:
            SpawnStageEntities(g_flyingShipDockAirshipEntities, 1);
            SpawnStageEntities(g_ninoShipDockNpc, 1);
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            SetGameFlag(0x584);
            if (!IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED)) {
                SpawnStageEntities(g_ninoShipDockCrowdBeforeScene, 3);
                STAGE_EVENT_SET_STEP(state, 1);
            } else {
                SpawnStageEntities(g_ninoShipDockCrowdAfterScene, 3);
                STAGE_EVENT_SET_STEP(state, 2);
                return;
            }
        case 1:
            if (!g_eventSceneFlags && !g_dialogueEvent.active) {
                if (!IsGameFlagSet(0x582) && !IsGameFlagSet(0x583))
                    return;
                SetGameFlag(FLAG_NINO_SECOND_BATTLE_STARTED);
                SetGameFlag(0x582);
                SetGameFlag(0x583);
                StartEventScene(EVENT_SCENE_NINO_39);
                STAGE_EVENT_SET_STEP(state, 2);
                return;
            }
            break;
    }
}

/* 0x800E73DC */
void SetupNinoShipDock(void)
{
    unsigned i;
    g_actorTypes = g_ninoShipDockActorTypes;
    g_modelTypes = g_ninoShipDockModelTypes;
    g_objectTypes = g_ninoShipDockObjectTypes;
    g_unitTypes = g_ninoShipDockUnitTypes;
    g_smallTypes = g_ninoShipDockSmallTypes;
    g_stageSpawnTriggers = g_ninoShipDockSpawnTriggers;
    g_stageSpawnGroups = g_ninoShipDockSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_ninoShipDockAreaSignals;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0x14);
    g_stageEventScenes = g_ninoShipDockEventScenes;
    g_stageVoiceClips = g_ninoShipDockVoiceClips;
    g_stageVoiceClipsHigh = g_ninoShipDockVoiceClipsHigh;
    if (g_storyProgress <= 6u)
        SetupStageAudio(MUSIC_NONE, 0);
    else if (g_storyProgress == 9 && IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED))
        SetupStageAudio(MUSIC_NINO_ISLAND_CRISIS, 0);
    else
        SetupStageAudio(MUSIC_NINO_ISLAND, 0);
    for (i = 0; i < 256; ++i)
        ((uint8_t *)g_lightPattern)[i] = rcossin_tbl[(i * 16 & ANGLE_MASK) * 2] / 80;
    g_minimapDrawer = DrawMinimapNinoIsland;
    g_stageMapDrawer = DrawMapNinoIsland;
}

/* 0x800E7580 */
void EnterNinoShipDockArea(int mode)
{
    LoadMapRenderHeader(&g_ninoShipDockMapTileTextures,
                        g_ninoShipDockAreaFogLevels[g_gameplayState.location.bytes.area],
                        &g_ninoShipDockAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_ninoShipDockBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_ninoShipDockBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_ninoShipDockAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_ninoShipDockAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareNinoShipDockArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_ninoShipDockAreaDoors[g_gameplayState.location.bytes.area];
    if (g_gameplayState.storyProgress == 6 && IsGameFlagSet(FLAG_NINO_SHIP_DOCK_SCENE_3E_SEEN))
        SelectSpecialWeaponMode(1);
    else
        SelectSpecialWeaponMode(0);
}

/* 0x800FA37C */
void FlagDestroyedMapPieces(SmallEntity *spawner)
{
    Model *entityModel;
    SceneObject *entityObject;
    if (IsGameFlagSet(FLAG_NINO_SHIP_DOCK_LOWER_PIECE_DESTROYED) == 0) {
        int cellIndex;
        cellIndex = g_mapCellCountX * (58 - g_mapCellMinZ) + 64;
        cellIndex -= g_mapCellMinX;
        if ((short)GetMapPieceLife(g_mapCells[cellIndex].attribute) < 0) {
            SetGameFlag(FLAG_NINO_SHIP_DOCK_LOWER_PIECE_DESTROYED);
        }
    }
    if (IsGameFlagSet(FLAG_NINO_SHIP_DOCK_UPPER_LEFT_PIECE_DESTROYED) == 0) {
        int cellIndex;
        cellIndex = g_mapCellCountX * (68 - g_mapCellMinZ) + 64;
        cellIndex -= g_mapCellMinX;
        if ((short)GetMapPieceLife(g_mapCells[cellIndex].attribute) < 0) {
            SetGameFlag(FLAG_NINO_SHIP_DOCK_UPPER_LEFT_PIECE_DESTROYED);
        }
    }
    if (IsStageFlagSet(STAGE_FLAG_NINO_SHIP_DOCK_FLUTTER_SINKING) != 0) {
        RaiseAreaSignal((signed char)spawner->spawn.settings.spawnSetting, 0x200);
    }
    if (IsGameFlagSet(FLAG_NINO_SHIP_DOCK_UPPER_RIGHT_PIECE_DESTROYED) == 0) {
        int cellIndex;
        cellIndex = g_mapCellCountX * (68 - g_mapCellMinZ) + 68;
        cellIndex -= g_mapCellMinX;
        if ((short)GetMapPieceLife(g_mapCells[cellIndex].attribute) < 0) {
            entityModel = CreateCommonModel();
            if (entityModel != 0) {
                entityModel->flags = ENTITY_ACTIVE;
                entityModel->type = 7;
                entityModel->subtype = 0;
                entityModel->variant = 0;
                entityModel->spawnFlags |= 2;
                entityModel->position.components.x.value = 0xa000000;
                entityModel->position.components.y.value = -0x9000000;
                entityModel->position.components.z.value = 0xa000000;
                entityModel->spawn.values.spawnValue = 0x200;
                entityModel->spawn.values.spawnValue2 = 4;
            }
            entityObject = CreateStageObject();
            if (entityObject != 0) {
                entityObject->flags = ENTITY_ACTIVE;
                entityObject->type = 3;
                entityObject->variant = 0x82;
                entityObject->spawnFlags |= 2;
                entityObject->spawn.settings.spawnSetting = 2;
                entityObject->spawn.settings.spawnSetting2 = 0;
                entityObject->position.components.x.value = 0xa000000;
                entityObject->position.components.y.value = -0x8000000;
                entityObject->position.components.z.value = 0xa000000;
            }
            entityModel = CreateStageModel();
            if (entityModel != 0) {
                entityModel->flags = ENTITY_ACTIVE;
                entityModel->type = 3;
                entityModel->subtype = 0;
                entityModel->variant = 1;
                entityModel->position.components.x.value = 0xa000000;
                entityModel->position.components.y.value = -0x8000000;
                entityModel->position.components.z.value = 0xa000000;
                entityModel->spawn.values.spawnValue = 0;
                entityModel->spawn.values.spawnValue2 = 0x1e;
            }
            entityModel = CreateCommonModel();
            if (entityModel != 0) {
                entityModel->flags = ENTITY_ACTIVE;
                entityModel->type = 7;
                entityModel->subtype = 0;
                entityModel->variant = 0;
                entityModel->spawnFlags |= 2;
                entityModel->position.components.x.value = 0x7000000;
                entityModel->position.components.y.value = -0x8000000;
                entityModel->position.components.z.value = 0xb000000;
                entityModel->spawn.values.spawnValue = 0x100;
                entityModel->spawn.values.spawnValue2 = 4;
            }
            entityModel = CreateStageModel();
            if (entityModel != 0) {
                entityModel->flags = ENTITY_ACTIVE;
                entityModel->type = 3;
                entityModel->subtype = 0;
                entityModel->variant = 0;
                entityModel->position.components.x.value = 0x7000000;
                entityModel->position.components.y.value = -0x8000000;
                entityModel->position.components.z.value = 0xb000000;
                entityModel->spawn.values.spawnValue = 0;
                entityModel->spawn.values.spawnValue2 = 0x1e;
            }
            SetGameFlag(FLAG_NINO_SHIP_DOCK_UPPER_RIGHT_PIECE_DESTROYED);
        }
    }
}

/* 0x800F9CA4 */
void NinoShipDockSpawner_Variant0(SmallEntity *self)
{
    ShipDockSpawnerWork *data;
    ShipDockFollower *follower;
    Model *ownerModel;
    ShipDockSpawnGroup *group;
    int variant;
    int routeIndex;
    int j;
    unsigned int remaining;
    int stageFlag;
    Actor *actor;
    ShipDockRoutePoint *routePoint;
    ShipDockPoint *target;
    EntityPosition targetPosition;
    data = SHIP_DOCK_SPAWNER_WORK(self);
    ownerModel = &g_models[(signed char)self->spawn.settings.spawnSetting - MODEL_FIRST_INDEX];
    group = &g_ninoShipDockGroups[self->variant];
    if (IsGameFlagSet(FLAG_MUTTI_THIRD_PHASE_STARTED) != 0) {
        routeIndex = 3;
    } else {
        routeIndex = IsGameFlagSet(FLAG_MUTTI_SECOND_PHASE_STARTED) != 0 ? 2 : 0;
    }
    j = 0;
    routeIndex += self->variant * 8;
    variant = self->variant;
    remaining = group->count;
    follower = data->followers;
    while (remaining-- > 0) {
        stageFlag = group->firstStageFlag + j;
        if (IsStageFlagSet(stageFlag) != 0) {
            follower->state = 1;
        }
        switch (follower->state) {
            case 0:
                actor = &g_actors[follower->slot - ACTOR_FIRST_INDEX];
                if (follower->slot != 0 && (actor->flags & ENTITY_ACTIVE) != 0 && actor->type == 0x2d &&
                    actor->subtype != 0 && actor->position.coordinates.z.value >= 0x4000000 &&
                    actor->position.coordinates.y.value >= -0x6800000 &&
                    ((uint32_t)actor->position.coordinates.x.value + 0x2000000U) <= 0x4000000 &&
                    IsOffScreenAndFar(&actor->position.coordinates, 128) != 0) {
                    ENTITY_START_STATE(actor, 4);
                }
                break;
            case 1:
                if ((signed char)ownerModel->spawn.settings.spawnSetting == 0 &&
                    IsStageFlagSet(STAGE_FLAG_NINO_SHIP_DOCK_MUTTI_WRECK_GONE) == 0 && (g_frameCounter & 7) == 0 &&
                    (g_frameCounter & 0x38) == (variant * 32 + j * 8)) {
                    routePoint = g_ninoShipDockRoutes[routeIndex];
                    follower->route = routeIndex;
                    target = &g_ninoShipDockTargetSpot[routePoint->spot];
                    follower->node = 0;
                    follower->slot = 0;
                    actor = CreateActor();
                    if (actor != 0) {
                        actor->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                        actor->type = 0x2d;
                        actor->spawnFlags |= 2;
                        actor->subtype = 1;
                        actor->variant = 4;
                        actor->spawn.settings.spawnSetting = group->spawnBits | routePoint->spawnBits;
                        actor->spawn.settings.spawnSetting2 = 0;
                        actor->spawn.settings.spawnSetting3 = self->spawn.settings.spawnSetting;
                        actor->spawn.settings.spawnSetting4 = stageFlag;
                        actor->headPitchData.targetX = target->x;
                        actor->headTurnData.targetZ = target->z;
                        actor->rotation.heading = routePoint->heading << 4;
                        follower->slot = actor->index;
                        TrackCountingSpawn(actor, stageFlag);
                        ClearStageFlag(stageFlag);
                        if (routePoint->action != 0) {
                            follower->state = 0;
                        } else {
                            follower->state = 2;
                        }
                    }
                }
                break;
            case 2:
                actor = &g_actors[follower->slot - ACTOR_FIRST_INDEX];
                if (follower->slot != 0) {
                    if ((actor->flags & ENTITY_ACTIVE) != 0 && actor->type == 0x2d && actor->subtype != 0) {
                        routePoint = &g_ninoShipDockRoutes[follower->route][follower->node];
                        target = &g_ninoShipDockTargetSpot[routePoint->spot];
                        targetPosition.x.value = target->x * 65536;
                        targetPosition.z.value = target->z * 65536;
                        if (GetDistanceXZ(&actor->position.coordinates, &targetPosition) < 128) {
                            follower->node++;
                            routePoint = &g_ninoShipDockRoutes[follower->route][follower->node];
                            target = &g_ninoShipDockTargetSpot[routePoint->spot];
                            actor->headPitchData.targetX = target->x;
                            actor->headTurnData.targetZ = target->z;
                            actor->spawn.settings.spawnSetting =
                                routePoint->spawnBits | actor->spawn.settings.spawnSetting & 0x3f;
                            if (routePoint->action != 0) {
                                follower->state = 0;
                                if (routePoint->action == 2) {
                                    actor->spawn.settings.spawnSetting = 0;
                                }
                            }
                        }
                        if (actor->position.coordinates.z.value >= 0x4000000 &&
                            actor->position.coordinates.y.value >= -0x6800000 &&
                            ((uint32_t)actor->position.coordinates.x.value + 0x2000000U) <= 0x4000000 &&
                            IsOffScreenAndFar(&actor->position.coordinates, 128) != 0) {
                            ENTITY_START_STATE(actor, 4);
                        }
                    } else {
                        follower->slot = 0;
                    }
                }
                break;
        }
        j++;
        follower++;
    }
    if (data->switchedRoutes == 0 && IsGameFlagSet(FLAG_NINO_SHIP_DOCK_UPPER_LEFT_PIECE_DESTROYED) != 0) {
        remaining = group->count;
        follower = data->followers;
        while (remaining-- > 0) {
            if (follower->state == 2 && follower->route == 0 && follower->node < 3) {
                follower->route++;
            }
            follower++;
        }
        data->switchedRoutes = 1;
    }
    if (data->gatheredActors == 0 && IsStageFlagSet(STAGE_FLAG_NINO_SHIP_DOCK_FLUTTER_SINKING) == 0 &&
        IsGameFlagSet(0x684) != 0) {
        remaining = group->count;
        follower = data->followers;
        while (remaining-- > 0) {
            switch (follower->state) {
                case 2:
                    follower->route += 4;
                    actor = &g_actors[follower->slot - ACTOR_FIRST_INDEX];
                    if (follower->slot != 0) {
                        actor->spawn.settings.spawnSetting = 2;
                        actor->spawn.settings.spawnSetting2 = 1;
                    }
                    break;
                case 0:
                    actor = &g_actors[follower->slot - ACTOR_FIRST_INDEX];
                    if (follower->slot != 0) {
                        target = &g_ninoShipDockTargetSpot[9];
                        actor->headPitchData.targetX = target->x;
                        actor->headTurnData.targetZ = target->z;
                        actor->spawn.settings.spawnSetting = 2;
                        actor->spawn.settings.spawnSetting2 = 1;
                    }
                    break;
            }
            follower++;
        }
        data->gatheredActors = 1;
    }
}

/* 0x800F99E0 */
void NinoShipDockSpawner_Init(SmallEntity *self)
{
    ShipDockFollower *followers;
    ShipDockFollower *follower;
    Actor *actor;
    ShipDockSpawnGroup *group;
    short *place;
    int i;
    ShipDockPoint *target;
    int stageFlag;
    unsigned int remaining;
    uint32_t *end;

    end = &self->data.words[1];
    ZeroWordRange(&self->data, end);
    switch (self->variant) {
        case 0:
            followers = SHIP_DOCK_SPAWNER_WORK(self)->followers;
            ZeroWordRange(followers, end);
            follower = followers;
            group = &g_ninoShipDockGroups[self->variant];
            i = 0;
            remaining = group->count;
            place = g_ninoShipDockGroupSpots[self->variant];
            while (remaining-- > 0) {
                stageFlag = group->firstStageFlag + i;
                target = &g_ninoShipDockTargetSpot[0];
                follower->node = 0;
                follower->slot = 0;
                actor = CreateActor();
                if (actor != 0) {
                    actor->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                    actor->type = 0x2d;
                    actor->subtype = 1;
                    actor->spawnFlags |= 2;
                    actor->variant = 0;
                    actor->spawn.settings.spawnSetting = group->spawnSetting;
                    actor->spawn.settings.spawnSetting2 = 0;
                    actor->spawn.settings.spawnSetting3 = self->spawn.settings.spawnSetting;
                    actor->spawn.settings.spawnSetting4 = stageFlag;
                    actor->position.coordinates.x.value = place[0] << 16;
                    actor->position.coordinates.y.value = place[1] << 16;
                    actor->position.coordinates.z.value = place[2] << 16;
                    actor->headPitchData.targetX = target->x;
                    actor->headTurnData.targetZ = target->z;
                    actor->rotation.heading = place[3];
                    follower->slot = actor->index;
                    TrackCountingSpawn(actor, stageFlag);
                    ClearStageFlag(stageFlag);
                    follower->state = 0;
                }
                i++;
                follower++;
            }
            break;
        case 1:
            followers = SHIP_DOCK_SPAWNER_WORK(self)->followers;
            ZeroWordRange(followers, end);
            follower = followers;
            group = &g_ninoShipDockGroups[self->variant];
            i = 0;
            remaining = group->count;
            while (remaining-- > 0) {
                stageFlag = group->firstStageFlag + i;
                follower->node = 0;
                follower->slot = 0;
                SetStageFlag(stageFlag);
                follower->state = 0;
                i++;
                follower++;
            }
            break;
        case 2:
            self->spawn.settings.spawnSetting = FindAreaSignal(0x20, 0x2d, 1);
            break;
        case 3:
            SMALL_SPAWNER_DATA(self)->timer2Data.timer2 = 0xa8c;
            break;
    }
    ENTITY_START_STATE(self, 1);
}

extern SmallEntityFunc g_ninoShipDockSpawnerVariants[];

/* 0x800F9C68 */
void NinoShipDockSpawner_RunVariant(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_ninoShipDockSpawnerVariants, variant)(self);
}

extern SmallEntityFunc g_ninoShipDockSpawnerStates[];

/* 0x800F99A4 */
void UpdateNinoShipDockSpawner(SmallEntity *self)
{
    g_ninoShipDockSpawnerStates[self->state](self);
}

/* 0x800E76DC */
void PrepareNinoShipDockArea(void)
{
    unsigned cellIndex;
    unsigned progress;
    SetAreaAutoNav(4, g_ninoShipDockAutoNavAreas, g_ninoShipDockAutoNavExits);
    progress = g_gameplayState.storyProgress;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    if (progress >= 7 && g_gameplayState.location.bytes.area == 0) {
        cellIndex = g_mapCellCountX * (62 - g_mapCellMinZ) + 60;
        cellIndex -= g_mapCellMinX;
        SetMapPieceState(g_mapCells[cellIndex].attribute, 2);
    }
}
