#include "background_layer_data.h"
#include "area_transition.h"
#include "flag_names.h"
#include "game_functions.h"
#include "stage_59.h"
#include "scene_data.h"
#include "yosyonke_city.h"
#include "game_globals.h"
#include "sound_names.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


extern MapTileTextures g_stage5AMapTileTextures;
extern uint32_t g_stage5AFogLevels[];
extern MapRenderSettings g_stage5AAreaDrawSettings[];
extern BackgroundLayerSettings **g_stage5ABackgroundLayers[];
extern uint32_t *g_stage5ABackdrops[];
extern EntitySpawn *g_stage5AAreaEntities[];
extern AreaCamera g_stage5AAreaCameras[];
extern AreaDoor *g_stage5AAreaDoors[];

/* 0x800E701C */
void SetupStage5A(void)
{
    g_actorTypes = g_stage59ActorTypes;
    g_modelTypes = g_stage5AStageModelTypes;
    g_objectTypes = g_emptyObjectTypes;
    g_unitTypes = g_stage59UnitTypes;
    g_smallTypes = g_stage59SmallTypes;
    g_stageSpawnTriggers = g_stage59SpawnTriggers;
    g_stageSpawnGroups = g_stage59SpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_stage5AStagePaletteFadeList;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_stage5AEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_NONE, 0);
    g_minimapDrawer = DrawMinimapStage59To5B;
}

/* 0x800E710C */
void EnterStage5AArea(int mode)
{
    LoadMapRenderHeader(&g_stage5AMapTileTextures, g_stage5AFogLevels,
                        &g_stage5AAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_stage5ABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage5ABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage5AAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage5AAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareStages59To5BArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_stage5AAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}
