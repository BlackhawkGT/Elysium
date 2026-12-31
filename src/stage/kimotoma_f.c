#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "background_layer_sources.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_gameplay.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "kimotoma_f_spawns.h"
#include "kimotoma_f_stage.h"
#include "kimotoma_stage_loading.h"
#include "main_disc.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "world_units.h"

extern EntitySpawn g_kimotomaFLandingPadNpcs[2];

/* 0x801014FC */
/* A grid rectangle given as x, z, width and depth. */
CellArea g_kimotomaFMoleArea = { -4, -3, 7, 5 };

/* 0x800FA9BC */
void UpdateServbotMoleSpawner(SmallEntity *self)
{
    g_servbotMoleSpawnerData = (ServbotMoleSpawnerData *)&self->position;
    g_servbotMoleSpawnerStates[self->state](self);
}

/* 0x800FAA04 */
void ServbotMoleSpawner_InitRandomTimer(SmallEntity *self)
{
    uint32_t seed;
    ZeroWordRange(&self->position, &self->data.words[1]);
    seed = NEXT_RANDOM2();
    g_servbotMoleSpawnerData->timer = (seed & 0x3f) + 180;
    ENTITY_START_STATE(self, 1);
}

/* 0x800FAA74 */
void ServbotMoleSpawner_SpawnMoles(SmallEntity *self)
{
    uint32_t i;
    int distance;
    int angle;
    uint32_t seed;
    Player *player;
    g_servbotMoleSpawnerData->count = 0;
    for (i = 0; i < 3; i++) {
        if (g_servbotMoleSpawnerData->live[i] != 0) {
            g_servbotMoleSpawnerData->count++;
        }
    }
    switch (self->step) {
        case 0:
            if (g_servbotMoleSpawnerData->count < 3) {
                g_servbotMoleSpawnerData->timer--;
                if ((uint16_t)g_servbotMoleSpawnerData->timer == 0) {
                    seed = NEXT_RANDOM2();
                    g_servbotMoleSpawnerData->timer = (seed & 0x3f) + 180;
                    g_servbotMoleSpawnerData->retries = 0;
                    self->step++;
                }
            }
            break;
        case 1:
            NEXT_RANDOM2();
            distance = (g_randomSeed & 0x3ff) + 1536;
            if (g_servbotMoleSpawnerData->retries < 10 &&
                IsInCellArea(&g_player.position.coordinates, &g_kimotomaFMoleArea) == 0) {
                angle = ((g_randomSeed >> 10) & 0x3ff) - 512;
                g_servbotMoleSpawnerData->retries++;
            } else {
                angle = ((g_randomSeed >> 10) & ANGLE_MASK) - 2048;
            }
            angle += g_cameraState.rotation.angles.yaw;
            g_workPoint.parts = MakeHeadingVectorXZ((short)angle, -distance);
            player = &g_player;
            g_workPoint.parts.x += player->position.components.x.parts.units;
            g_workPoint.parts.y += player->position.components.y.parts.units;
            g_workPoint.parts.z += player->position.components.z.parts.units;
            if (ServbotMoleSpawner_SpawnMole(self, (short *)&g_workPoint) != 0) {
                self->step = 0;
            }
            break;
    }
}

/* 0x800FACF8 */
int ServbotMoleSpawner_SpawnMole(void *self, short *position)
{
    EntityPosition spot;
    Actor *actor;
    int i;
    /* The height goes through the stack before it is tested. */
    volatile int floorHeight;
    spot.x.value = position[0] << 16;
    spot.y.value = position[1] << 16;
    spot.z.value = position[2] << 16;
    floorHeight = FindFloorHeightAt(&spot, g_kimotomaFFloorTestShape, 32767, 2);
    if (floorHeight >= 0) {
        if (IsInCellArea(&spot, &g_kimotomaFSpawnArea) == 0) {
            return 0;
        }
        actor = CreateActor();
        if (actor != 0) {
            actor->flags = ENTITY_ACTIVE;
            actor->spawnFlags |= 10;
            actor->type = 0x78;
            actor->subtype = 0;
            actor->variant = 0;
            actor->statsRow = 0;
            actor->position.coordinates = spot;
            actor->rotation.pitch = 0;
            actor->rotation.heading = GetHeadingTo(&g_player.position.coordinates, &actor->position.coordinates);
            actor->rotation.roll = 0;
            g_servbotMoleSpawnerData->count++;
            for (i = 0; i < 3; i++) {
                if (g_servbotMoleSpawnerData->live[i] == 0) {
                    g_servbotMoleSpawnerData->live[i] = 1;
                    actor->spawn.removedFlag = &g_servbotMoleSpawnerData->live[i];
                    break;
                }
            }
            return 1;
        }
    }
    return 0;
}

/* 0x800E7334 */
void SetupKimotomaF(void)
{
    g_actorTypes = g_kimotomaFActorTypes;
    g_modelTypes = g_kimotomaFModelTypes;
    g_objectTypes = g_kimotomaFObjectTypes;
    g_unitTypes = g_kimotomaFUnitTypes;
    g_smallTypes = g_kimotomaFSmallTypes;
    g_stageSpawnTriggers = g_kimotomaFSpawnTriggers;
    g_stageSpawnGroups = g_kimotomaFSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageWalkRoutes = g_kimotomaFWalkRoutes;
    g_stageEventScenes = g_kimotomaFEventScenes;
    g_stageVoiceClips = g_kimotomaFVoiceClips;
    g_stageVoiceClipsHigh = g_kimotomaFVoiceClipsHigh;
    if (g_storyProgress < 13u) {
        SetupStageAudio(MUSIC_NONE, 0);
        SetStageAudioParameters(MUSIC_KIMOTOMA_CRISIS, 0xFE, 2, 2);
    } else
        SetupStageAudio(MUSIC_KIMOTOMA, 0);
    g_minimapDrawer = DrawMinimapOutdoor;
    g_stageMapDrawer = DrawMapSaulKadaIsland;
}

/* 0x800E7484 */
void EnterKimotomaF_Area(int mode)
{
    LoadMapRenderHeader(&g_kimotomaFMapTileTextures, g_kimotomaFFogLevels,
                        &g_kimotomaFAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_kimotomaFBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_kimotomaFBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_kimotomaFAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_kimotomaFAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareKimotomaF_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_kimotomaFAreaDoors[g_gameplayState.location.bytes.area];
    if (g_gameplayState.storyProgress < 13u && g_gameplayState.location.bytes.area != 1)
        SelectSpecialWeaponMode(1);
    else
        SelectSpecialWeaponMode(0);
}

/* 0x800E8100 */
void PrepareKimotomaF_Area(void)
{
    unsigned int cellIndex;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    if (g_gameplayState.storyProgress < 13) {
        SetAreaAutoNav(6, g_kimotomaFEarlyAutoNavAreas, &g_kimotomaFEarlyAutoNavExits);
    } else {
        SetAreaAutoNav(6, g_kimotomaRuinGateAutoNavTargets, &g_kimotomaRuinGateAutoNavExits);
    }
    if (g_gameplayState.location.bytes.area == 3) {
        if (g_gameplayState.storyProgress < 13) {
            cellIndex = g_mapCellCountX * (64 - g_mapCellMinZ) + 64;
            cellIndex -= g_mapCellMinX;
            SetMapPieceState(g_mapCells[cellIndex].attribute, 1);
        } else {
            cellIndex = g_mapCellCountX * (64 - g_mapCellMinZ) + 64;
            cellIndex -= g_mapCellMinX;
            SetMapPieceState(g_mapCells[cellIndex].attribute, 0);
        }
    }
    if (g_gameplayState.location.bytes.area == 2 && g_gameplayState.storyProgress > 12) {
        MapCell **cells;
        cellIndex = g_mapCellCountX * (63 - g_mapCellMinZ) + 63;
        cells = &g_mapCells;
        cellIndex -= g_mapCellMinX;
        SetMapPieceState((*cells)[cellIndex].attribute, 1);
        cellIndex = g_mapCellCountX * (64 - g_mapCellMinZ) + 63;
        cellIndex -= g_mapCellMinX;
        SetMapPieceState((*cells)[cellIndex].attribute, 1);
        cellIndex = g_mapCellCountX * (63 - g_mapCellMinZ) + 64;
        cellIndex -= g_mapCellMinX;
        SetMapPieceState((*cells)[cellIndex].attribute, 1);
        cellIndex = g_mapCellCountX * (64 - g_mapCellMinZ) + 64;
        cellIndex -= g_mapCellMinX;
        SetMapPieceState((*cells)[cellIndex].attribute, 1);
    }
}

/* 0x800E87A0 */
void KimotomaF_UnlockDoor1(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        state->step++;
    }
}

/* 0x800E8468 */
void UpdateKimotomaF_Area1_Story12(StageEventState *state)
{
    KimotomaFArea1Spawns *spawns;
    int isGameFlagSet;
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        isGameFlagSet = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_RED_BONNE_KEY);
        if (isGameFlagSet == 0) {
            SetGameFlag(FLAG_DOOR_LOCKED(2));
        } else {
            ClearGameFlag(FLAG_DOOR_LOCKED(2));
        }
        spawns = &g_kimotomaFArea1Spawns;
        SpawnStageEntities(spawns->townspeople, 2);
        SpawnStageEntities(spawns->story12Npc, 2);
        state->step++;
    }
}

/* 0x800E87E8 */
void UpdateKimotomaF_Area1_Story13To20(StageEventState *state)
{
    KimotomaFArea1Spawns *spawns;
    int flagSet;
    switch (state->step) {
        case 0:
            spawns = &g_kimotomaFArea1Spawns;
            SpawnStageEntities(spawns->townspeople, 2);
            SetGameFlag(FLAG_DOOR_LOCKED(1));
            flagSet = IsGameFlagSet(FLAG_KIMOTOMA_FOUNDER_STATUE_BROKEN);
            if (flagSet == 0 || (flagSet = IsGameFlagSet(FLAG_KIMOTOMA_FOUNDER_STATUE_FUNDED), flagSet != 0)) {
                SpawnStageEntities(&spawns->founderStatue, 1);
                SetGameFlag(FLAG_KIMOTOMA_FOUNDER_STATUE_SHOWN);
            }
            state->step++;
            break;
        case 1:
            flagSet = IsGameFlagSet(FLAG_IN_RACE);
            if (flagSet == 0) {
                return;
            }
            StashPlayerEquipment();
            if (IsGameFlagSet(FLAG_KIMOTOMA_F_MANDA_CIRCUIT_CHOSEN) != 0) {
                ResetMessageBox(1, 1);
                OpenMessageBox(1, DIALOGUE_TEXT_TABLE, MESSAGE_KIMOTOMA_F_WARP_TO_STAGE_59);
            } else if (IsGameFlagSet(FLAG_KIMOTOMA_F_CALINCA_CIRCUIT_CHOSEN) != 0) {
                ResetMessageBox(1, 1);
                OpenMessageBox(1, DIALOGUE_TEXT_TABLE, MESSAGE_KIMOTOMA_F_WARP_TO_STAGE_5A);
            } else if (IsGameFlagSet(FLAG_KIMOTOMA_F_SAUL_KADA_CIRCUIT_CHOSEN) != 0) {
                ResetMessageBox(1, 1);
                OpenMessageBox(1, DIALOGUE_TEXT_TABLE, MESSAGE_KIMOTOMA_F_WARP_TO_STAGE_5B);
            }
            state->step++;
            break;
    }
}

/* 0x800E89E4 */
void KimotomaF_UnlockDoor1_2(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        state->step++;
    }
}

/* 0x800E8934 */
void UpdateKimotomaF_RuinGate_Story13To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_kimotomaRuinGateStory12Entities, 2);
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        state->step++;
    }
}

/* 0x800E8508 */
void UpdateKimotomaF_RuinGate_Story12(StageEventState *state)
{
    int flagSet;
    switch (state->step) {
        case 0:
            SetGameFlag(FLAG_ALL_DOORS_LOCKED);
            flagSet = IsGameFlagSet(FLAG_KIMOTOMA_RUIN_GATE_SCENE_SEEN);
            if (flagSet == 0) {
                StartEventScene(EVENT_SCENE_SAUL_KADA_5D);
                SetGameFlag(FLAG_KIMOTOMA_RUIN_GATE_SCENE_SEEN);
            }
            state->step++;
            break;
        case 1:
            flagSet = IsGameFlagSet(FLAG_BLITZKRIEG_DEFEATED);
            if (flagSet != 0) {
                IncrementSceneCommandCounter();
                StartEventScene(EVENT_SCENE_SAUL_KADA_5E);
                SetGameFlag(FLAG_BLITZKRIEG_DEFEATED);
                state->step++;
            }
            break;
        case 2:
            SetAreaAutoNav(6, g_kimotomaRuinGateAutoNavTargets, &g_kimotomaRuinGateAutoNavExits);
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            SetGameFlag(FLAG_DOOR_LOCKED(1));
            ClearGameFlag(FLAG_DOOR_LOCKED(2));
            SpawnStageEntities(g_kimotomaRuinGateStory12Entities, 3);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 1);
            state->step++;
            break;
    }
}

/* 0x800E898C */
void UpdateKimotomaF_LandingPad(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_kimotomaFLandingPadNpcs, 2);
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        state->step++;
    }
}

/* 0x800FAE4C */
void UpdateKimotomaMudPatch_KimotomaF(SmallEntity *self)
{
    Player *player = &g_player;
    Unit *unit;

    if (self->position.y < player->position.components.y.parts.units && (signed char)player->airborne == 0) {
        player->maxSinkDepth = 24;
        player->slowdown = 12;
        if (player->action != 0 && player->action != 0xd && (NEXT_RANDOM2() & 1) != 0) {
            unit = CreateCommonUnit();
            if (unit != 0) {
                unit->flags = ENTITY_ACTIVE;
                unit->type = 3;
                unit->variant = 0x1f;
                unit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                unit->spawnFlags |= 5;
                unit->position.x =
                    (player->position.components.x.parts.units +
                     (player->position.components.x.parts.units - player->previousPosition.x.parts.units) * 2) >>
                    g_mapScaleShift;
                unit->position.y = player->position.components.y.parts.units >> g_mapScaleShift;
                unit->position.z =
                    (player->position.components.z.parts.units +
                     (player->position.components.z.parts.units - player->previousPosition.z.parts.units) * 2) >>
                    g_mapScaleShift;
                *(uint16_t *)&unit->spawn.values.spawnValue = NEXT_RANDOM2() & 0xfff;
            }
        }
    }
}

/* 0x800E8420 */
void UnlockAllDoors(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E8768 */
void UpdateAreaDefault2(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}

/* 0x800E8784 */
void UpdateAreaDefault3(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
    }
}
