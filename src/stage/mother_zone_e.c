#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_data.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "mother_zone.h"
#include "mother_zone_map.h"
#include "nino_roof_spawners.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_loading.h"
#include "trigger_spawner.h"

extern StageAreaUpdate g_motherZoneEAreaUpdates[];

extern MapTileTextures g_motherZoneEMapTileTextures;

extern uint32_t g_motherZoneEFogLevels[];

extern MapRenderSettings g_motherZoneEAreaDrawSettings[];

extern BackgroundLayerSettings **g_motherZoneEBackgroundLayers[];

extern uint32_t *g_motherZoneEBackdrops[];

extern EntitySpawn *g_motherZoneEAreaEntities[];

extern AreaCamera g_motherZoneEAreaCameras[];

extern AreaDoor *g_motherZoneEAreaDoors[];

/* 0x800E7424 */
void UpdateMotherZoneE_Area1(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            state->step = 1;
            if (!IsGameFlagSet(FLAG_MOTHER_ZONE_RIMBLEMENJI_DEFEATED)) {
                SetGameFlag(FLAG_ALL_DOORS_LOCKED);
                SpawnStageEntities(g_motherZoneERimblemenji, 1);
            }
            /* fall through */
        case 1:
            if (IsGameFlagSet(FLAG_MOTHER_ZONE_RIMBLEMENJI_DEFEATED)) {
                ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            }
            break;
    }
}

/* 0x800E7148 */
void SetupMotherZoneE(void)
{
    g_actorTypes = g_motherZoneEActorTypes;
    g_modelTypes = g_motherZoneEModelTypes;
    g_objectTypes = g_motherZoneEObjectTypes;
    g_unitTypes = g_motherZoneEUnitTypes;
    g_smallTypes = g_motherZoneESmallTypes;
    g_stageSpawnTriggers = g_motherZoneESpawnTriggers;
    g_stageSpawnGroups = g_motherZoneESpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_motherZoneEAreaSignals;
    g_stagePaletteFades = g_motherZoneEPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_motherZoneEEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_MOTHER_ZONE, 1);
    g_stageMapDrawer = DrawMapMotherZone;
    g_minimapDrawer = DrawMinimapMotherZone;
}

/* 0x800E73B0 */
void UpdateMotherZoneE(void)
{
    g_motherZoneEAreaUpdates[g_currentArea](&g_stageEventState);
}

/* 0x800E7250 */
void EnterMotherZoneE_Area(int mode)
{
    LoadMapRenderHeader(&g_motherZoneEMapTileTextures, g_motherZoneEFogLevels,
                        &g_motherZoneEAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_motherZoneEBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_motherZoneEBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_motherZoneEAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_motherZoneEAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_motherZoneEAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800E73F4 */
void MotherZoneE_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E74CC */
void MotherZoneE_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E74FC */
void MotherZoneE_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E752C */
void MotherZoneE_CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}
