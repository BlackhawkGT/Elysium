#include "background_layer_data.h"
#include "area_transition.h"
#include "flag_names.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "entity_spawn.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "scene_data.h"
#include "state_tables.h"
#include "area_camera.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "entity_descriptor_creation.h"
#include "stage_loading.h"
#include "trigger_spawner.h"
#include "mother_zone.h"
#include "sound_names.h"
#include "mother_zone_map.h"

/* 0x800E74E0 */
void UpdateMotherZoneC_Area1(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            state->step++;
            if (!IsGameFlagSet(FLAG_MOTHER_ZONE_C_AREA1_CLEARED)) {
                SetGameFlag(FLAG_ALL_DOORS_LOCKED);
                SpawnCountingGroup(0);
            }
        case 1:
            if (IsGameFlagSet(FLAG_MOTHER_ZONE_C_AREA1_CLEARED)) {
                ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            }
            break;
    }
}

extern StageAreaUpdate g_motherZoneCAreaUpdates[];

/* 0x800E746C */
void UpdateMotherZoneC(void)
{
    g_motherZoneCAreaUpdates[g_currentArea](&g_stageEventState);
}

extern ActorFunc *g_motherZoneCActorTypes[];
extern ModelFunc *g_motherZoneCModelTypes[];
extern StagePaletteFade g_motherZoneCPaletteFades[];
extern GroupSpawn *g_motherZoneCSpawnGroups[];
extern SpawnTrigger *g_motherZoneCSpawnTriggers[];

/* 0x800E71FC */
void SetupMotherZoneC(void)
{
    g_actorTypes = g_motherZoneCActorTypes;
    g_modelTypes = g_motherZoneCModelTypes;
    g_objectTypes = g_motherZoneCMotherZoneObjectTypes;
    g_unitTypes = g_motherZoneCMotherZoneUnitTypes;
    g_smallTypes = g_motherZoneCMotherZoneSmallTypes;
    g_stageSpawnTriggers = g_motherZoneCSpawnTriggers;
    g_stageSpawnGroups = g_motherZoneCSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_motherZoneCPaletteFades;
    g_cellZones = 0;
    ResetSpawners(4);
    g_stageEventScenes = g_motherZoneBEventScenes;
    g_stageVoiceClips = g_motherZoneCMotherZoneVoiceClips;
    g_stageVoiceClipsHigh = g_motherZoneCMotherZoneVoiceClipsHigh;
    SetupStageAudio(MUSIC_MOTHER_ZONE, 1);
    g_stageMapDrawer = DrawMapMotherZone;
    g_minimapDrawer = DrawMinimapMotherZone;
}

extern MapTileTextures g_motherZoneCMapTileTextures;
extern uint32_t g_motherZoneCFogLevels[];
extern MapRenderSettings g_motherZoneCAreaDrawSettings[];
extern BackgroundLayerSettings **g_motherZoneCBackgroundLayers[];
extern uint32_t *g_motherZoneCBackdrops[];
extern EntitySpawn *g_motherZoneCAreaEntities[];
extern AreaCamera g_motherZoneCAreaCameras[];
extern AreaDoor *g_motherZoneCAreaDoors[];

/* 0x800E730C */
void EnterMotherZoneC_Area(int mode)
{
    LoadMapRenderHeader(&g_motherZoneCMapTileTextures, g_motherZoneCFogLevels,
                        &g_motherZoneCAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_motherZoneCBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_motherZoneCBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_motherZoneCAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_motherZoneCAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_motherZoneCAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}
