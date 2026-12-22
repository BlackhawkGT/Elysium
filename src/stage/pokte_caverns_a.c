#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_data.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "entity_variant_dispatch.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_resource_bits.h"
#include "map_piece.h"
#include "player.h"
#include "pokte_caverns.h"
#include "pokte_caverns_map.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"

extern StageAreaUpdate g_pokteCavernsAAreaUpdates[];

extern MapTileTextures g_pokteCavernsAMapTileTextures;
extern uint32_t g_pokteCavernsAFogLevels[];
extern MapRenderSettings g_pokteCavernsAAreaDrawSettings[];
extern BackgroundLayerSettings **g_pokteCavernsABackgroundLayers[];
extern uint32_t *g_pokteCavernsABackdrops[];
extern EntitySpawn *g_pokteCavernsAAreaEntities[];
extern AreaCamera g_pokteCavernsAAreaCameras[];
extern AreaDoor *g_pokteCavernsAAreaDoors[];

/* 0x800E7454 */
void PreparePokteCavernsA_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    if (g_gameplayState.location.bytes.area == 4 && IsGameFlagSet(FLAG_POKTE_CAVERNS_A_AREA4_BLOCK_DESTROYED) != 0) {
        unsigned cellIndex;
        cellIndex = g_mapCellCountX * (68 - g_mapCellMinZ) + 64;
        cellIndex -= g_mapCellMinX;
        SetMapPieceState(g_mapCells[cellIndex].attribute, 1);
    }
    if (g_gameplayState.location.bytes.area == 0) {
        SetGameFlag(FLAG_POKTE_CAVERNS_A_AREA0_VISITED);
    }
}

/* 0x800E7160 */
void SetupPokteCavernsA(void)
{
    g_actorTypes = g_pokteCavernsAActorTypes;
    g_modelTypes = g_pokteCavernsAModelTypes;
    g_objectTypes = g_pokteCavernsAObjectTypes;
    g_unitTypes = g_pokteCavernsAUnitTypes;
    g_smallTypes = g_pokteCavernsASmallTypes;
    ClearGameFlag(FLAG_RUIN_ENEMY_LAYOUT_1);
    ClearGameFlag(FLAG_RUIN_ENEMY_LAYOUT_2);
    ClearGameFlag(FLAG_RUIN_ENEMY_LAYOUT_3);
    switch (NEXT_RANDOM2() & 3) {
        case 0:
        case 3:
            SetGameFlag(FLAG_RUIN_ENEMY_LAYOUT_1);
            g_stageSpawnTriggers = g_pokteCavernsASpawnTriggers;
            g_stageSpawnGroups = g_pokteCavernsALayout1SpawnGroups;
            break;
        case 1:
            SetGameFlag(FLAG_RUIN_ENEMY_LAYOUT_2);
            g_stageSpawnTriggers = g_pokteCavernsASpawnTriggers;
            g_stageSpawnGroups = g_pokteCavernsALayout2SpawnGroups;
            break;
        case 2:
            SetGameFlag(FLAG_RUIN_ENEMY_LAYOUT_3);
            g_stageSpawnTriggers = g_pokteCavernsASpawnTriggers;
            g_stageSpawnGroups = g_pokteCavernsASpawnGroups;
            break;
    }
    g_stageEncounters = 0;
    g_areaSignals = g_pokteCavernsAAreaSignals;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0x15);
    g_stageEventScenes = g_pokteCavernsAEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_POKTE_CAVERNS, 1);
    g_stageMapDrawer = DrawMapPokteCaverns;
    g_minimapDrawer = DrawMinimapPokteCaverns;
}

/* 0x800E7514 */
void UpdatePokteCavernsA(void)
{
    g_pokteCavernsAAreaUpdates[g_currentArea](&g_stageEventState);
}

/* 0x800E7324 */
void EnterPokteCavernsA_Area(int mode)
{
    LoadMapRenderHeader(&g_pokteCavernsAMapTileTextures, g_pokteCavernsAFogLevels,
                        &g_pokteCavernsAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_pokteCavernsABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_pokteCavernsABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_pokteCavernsAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_pokteCavernsAAreaCameras[g_gameplayState.location.bytes.area]);
    PreparePokteCavernsA_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_pokteCavernsAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800FCD54 */
void PokteCavernsA_SpawnGroup4AndMirumijeeAmbushSpawner(SmallEntity *spawner)
{
    SmallEntity *ambush;
    if (spawner->step == 0) {
        SpawnTriggerGroup(4);
        if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_1) != 0) {
            if (g_playerPosZHigh16 < -3840) {
                ambush = CreateSmallEntity();
                if (ambush != 0) {
                    ambush->flags = ENTITY_ACTIVE;
                    ambush->type = 0x12;
                    ambush->position.x = 512;
                    ambush->position.y = -512;
                    ambush->position.z = -3840;
                    ambush->spawn.settings.spawnSetting = 0;
                    ambush->spawn.settings.spawnSetting2 = 8;
                }
            } else {
                ambush = CreateSmallEntity();
                if (ambush != 0) {
                    ambush->flags = ENTITY_ACTIVE;
                    ambush->type = 0x12;
                    ambush->position.x = 512;
                    ambush->position.y = -512;
                    ambush->position.z = -1024;
                    *(signed char *)&ambush->spawn.settings.spawnSetting = -0x80;
                    ambush->spawn.settings.spawnSetting2 = 8;
                }
            }
        } else if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_2) != 0) {
            if (g_playerPosZHigh16 < -3840) {
                ambush = CreateSmallEntity();
                if (ambush != 0) {
                    ambush->flags = ENTITY_ACTIVE;
                    ambush->type = 0x12;
                    ambush->position.x = 512;
                    ambush->position.y = -512;
                    ambush->position.z = -3840;
                    ambush->spawn.settings.spawnSetting = 0;
                    ambush->spawn.settings.spawnSetting2 = 4;
                }
            } else {
                ambush = CreateSmallEntity();
                if (ambush != 0) {
                    ambush->flags = ENTITY_ACTIVE;
                    ambush->type = 0x12;
                    ambush->position.x = 512;
                    ambush->position.y = -512;
                    ambush->position.z = -1024;
                    *(signed char *)&ambush->spawn.settings.spawnSetting = -0x80;
                    ambush->spawn.settings.spawnSetting2 = 4;
                }
            }
        } else if (IsGameFlagSet(FLAG_POKTE_CAVERNS_MIRUMIJEE_AMBUSH_DONE) == 0) {
            SpawnPlacedActor(&g_pokteCavernsAGroup4Spawn, 1);
        }
        spawner->step = 1;
    } else if (spawner->step == 1 && IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_3) != 0 &&
               IsGameFlagSet(FLAG_POKTE_CAVERNS_MIRUMIJEE_AMBUSH_DONE) == 0 &&
               IsStageFlagSet(STAGE_FLAG_POKTE_CAVERNS_A_MIROC_DEFEATED) != 0) {
        spawner->step = 2;
        SetGameFlag(FLAG_POKTE_CAVERNS_MIRUMIJEE_AMBUSH_DONE);
    }
}

/* 0x800E7618 */
void UpdatePokteCavernsA_Area4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_POKTE_CAVERNS_A_AREA4_BLOCK_DESTROYED) == 0) {
        if ((short)GetMapPieceLife(
                g_mapCells[g_mapCellCountX * (68 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute) < 0) {
            SetGameFlag(FLAG_POKTE_CAVERNS_A_AREA4_BLOCK_DESTROYED);
        }
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E7558 */
void PokteCavernsA_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7588 */
void PokteCavernsA_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E75B8 */
void PokteCavernsA_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E75E8 */
void PokteCavernsA_CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E76BC */
void PokteCavernsA_CheckEventSceneRequest5(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E76EC */
void PokteCavernsA_CheckEventSceneRequest6(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E771C */
void PokteCavernsA_CheckEventSceneRequest7(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E774C */
void PokteCavernsA_CheckEventSceneRequest8(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E777C */
void PokteCavernsA_CheckEventSceneRequest9(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800FCC78 */
void PokteCavernsA_AmbushAtBombSchematicChest(SmallEntity *self)
{
    FlaggedEntitySpawn *record;
    signed char count;
    switch (self->step) {
        case 0:
            SpawnTriggerGroup(3);
            if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_3)) {
                if (IsGameFlagSet(FLAG_POKTE_CAVERNS_A_BOMB_SCHEMATIC_CHEST_OPENED))
                    return;
                self->step = 1;
                return;
            }
            self->step = 2;
            return;
        case 1:
            if (IsGameFlagSet(FLAG_POKTE_CAVERNS_A_BOMB_SCHEMATIC_CHEST_OPENED)) {
                record = g_pokteCavernsABombSchematicChestAmbush;
                count = 0;
                do {
                    SpawnPlacedActor(&record[count], 1);
                    count++;
                } while (count < 4);
                self->step = 2;
            }
            return;
        case 2:
            return;
    }
}

/* 0x800FCFE4 */
void PokteCavernsA_AmbushAtZennyChest(SmallEntity *self)
{
    FlaggedEntitySpawn *record;
    signed char count;
    switch (self->step) {
        case 0:
            SpawnTriggerGroup(7);
            if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_2)) {
                if (IsGameFlagSet(FLAG_POKTE_CAVERNS_A_4000_ZENNY_CHEST_OPENED))
                    return;
                self->step = 1;
                return;
            }
            self->step = 2;
            return;
        case 1:
            if (IsGameFlagSet(FLAG_POKTE_CAVERNS_A_4000_ZENNY_CHEST_OPENED)) {
                record = g_pokteCavernsAZennyChestAmbush;
                count = 0;
                do {
                    SpawnPlacedActor(&record[count], 1);
                    count++;
                } while (count < 5);
                self->step = 2;
            }
            return;
        case 2:
            return;
    }
}

/* 0x800FCB6C */
void PokteCavernsA_SpawnMirumijeeAmbushByPlayerZ(SmallEntity *trigger)
{
    SmallEntity *ambush;
    if (!trigger->step) {
        SpawnTriggerGroup(2);
        if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_1)) {
            if (g_playerPosZHigh16 < -2816) {
                ambush = CreateSmallEntity();
                if (ambush) {
                    ambush->flags = ENTITY_ACTIVE;
                    ambush->type = 0x12;
                    ambush->variant = 1;
                    ambush->position.x = -1024;
                    ambush->position.y = -512;
                    ambush->position.z = -1536;
                    ambush->spawn.settings.spawnSetting = 0;
                    ambush->spawn.settings.spawnSetting2 = 8;
                    ambush->spawn.settings.spawnSetting3 = 5;
                    ambush->spawn.settings.spawnSetting4 = 5;
                }
            } else {
                ambush = CreateSmallEntity();
                if (ambush) {
                    ambush->flags = ENTITY_ACTIVE;
                    ambush->type = 0x12;
                    ambush->variant = 1;
                    ambush->position.x = -1024;
                    ambush->position.y = -512;
                    ambush->position.z = -1536;
                    *(signed char *)&ambush->spawn.settings.spawnSetting = -0x40;
                    ambush->spawn.settings.spawnSetting2 = 8;
                    ambush->spawn.settings.spawnSetting3 = 5;
                    ambush->spawn.settings.spawnSetting4 = 5;
                }
            }
        }
        trigger->step = 1;
    }
}

/* 0x800FCA3C */
void PokteCavernsA_AmbushAtMimic(SmallEntity *self)
{
    FlaggedEntitySpawn *record;
    signed char count;
    uint8_t signal;
    switch (self->step) {
        case 0:
            if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_2)) {
                if (!IsStageFlagSet(STAGE_FLAG_POKTE_CAVERNS_A_MIMIC_DEFEATED)) {
                    record = g_pokteCavernsAMimic;
                    POKTE_CAVERNS_A_AMBUSH_TRIGGER_DATA(self)->placedActor = SpawnPlacedActor(record, 0);
                    self->step = 1;
                    return;
                }
            } else {
                SpawnTriggerGroup(1);
            }
            self->step = 2;
            break;
        case 1:
            if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_2) && !IsStageFlagSet(STAGE_FLAG_POKTE_CAVERNS_A_MIMIC_DEFEATED)) {
                signal = FindAreaSignalForEntity(POKTE_CAVERNS_A_AMBUSH_TRIGGER_DATA(self)->placedActor,
                                                 POKTE_CAVERNS_A_AMBUSH_TRIGGER_DATA(self)->placedActor->variant);
                if (ReadAreaSignal(signal, 2)) {
                    record = g_pokteCavernsAMimicAmbush;
                    count = 0;
                    do {
                        SpawnPlacedActor(&record[count], 1);
                        count++;
                    } while (count < 5);
                    self->step = 2;
                    return;
                }
            }
            break;
        case 2:
            break;
    }
}

/* 0x800FD0C0 */
void PokteCavernsA_SpawnGroup8Once(SmallEntity *trigger)
{
    if (!trigger->step) {
        SpawnTriggerGroup(8);
        trigger->step = 1;
    }
}

extern SmallEntityFunc g_pokteCavernsASpawnerStates[];

/* 0x800FC950 */
void UpdatePokteCavernsASpawner(SmallEntity *self)
{
    g_pokteCavernsASpawnerStates[self->state](self);
}

extern SmallEntityFunc g_pokteCavernsASpawnerVariants[];

/* 0x800FC9C0 */
void PokteCavernsA_RunSpawnerKind(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_pokteCavernsASpawnerVariants, variant)(self);
}
