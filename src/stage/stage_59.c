#include "background_layer_data.h"
#include "area_transition.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "stage_59.h"
#include "scene_data.h"
#include "yosyonke_city.h"
#include "sound_names.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* 0x800E701C */
void SetupStage59(void)
{
    g_actorTypes = g_stage59ActorTypes;
    g_modelTypes = g_stageModelTypes;
    g_objectTypes = g_emptyObjectTypes;
    g_unitTypes = g_stage59UnitTypes;
    g_smallTypes = g_stage59SmallTypes;
    g_stageSpawnTriggers = g_stage59SpawnTriggers;
    g_stageSpawnGroups = g_stage59SpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_stagePaletteFadeList;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_stage59EmptyEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_NONE, 0);
    g_minimapDrawer = DrawMinimapStage59To5B;
}

extern MapTileTextures g_stage59MapTileTextures;
extern uint32_t g_stage59FogLevels[];
extern MapRenderSettings g_stage59AreaDrawSettings[];
extern BackgroundLayerSettings **g_stage59BackgroundLayers[];
extern uint32_t *g_stage59Backdrops[];
extern EntitySpawn *g_stage59AreaEntities[];
extern AreaCamera g_stage59AreaCameras[];
extern AreaDoor *g_stage59AreaDoors[];

/* 0x800E710C */
void EnterStage59Area(int mode)
{
    LoadMapRenderHeader(&g_stage59MapTileTextures, g_stage59FogLevels,
                        &g_stage59AreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_stage59BackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage59Backdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage59AreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage59AreaCameras[g_gameplayState.location.bytes.area]);
    PrepareStages59To5BArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_stage59AreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}
