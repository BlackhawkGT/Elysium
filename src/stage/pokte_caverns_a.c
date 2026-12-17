#include "background_layer_data.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "map_piece.h"
#include "pokte_caverns.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "world_functions.h"
#include "pokte_caverns_map.h"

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

extern StageAreaUpdate g_pokteCavernsAAreaUpdates[];

/* 0x800E7514 */
void UpdatePokteCavernsA(void)
{
    g_pokteCavernsAAreaUpdates[g_currentArea](&g_stageEventState);
}

extern MapTileTextures g_pokteCavernsAMapTileTextures;
extern uint32_t g_pokteCavernsAFogLevels[];
extern MapRenderSettings g_pokteCavernsAAreaDrawSettings[];
extern BackgroundLayerSettings **g_pokteCavernsABackgroundLayers[];
extern uint32_t *g_pokteCavernsABackdrops[];
extern EntitySpawn *g_pokteCavernsAAreaEntities[];
extern AreaCamera g_pokteCavernsAAreaCameras[];
extern AreaDoor *g_pokteCavernsAAreaDoors[];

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
