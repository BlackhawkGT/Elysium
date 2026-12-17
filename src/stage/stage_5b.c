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


extern UnitFunc g_stage5BUnitTypes[];
extern ActorFunc *g_stage5BActorTypes[];
extern ModelFunc *g_stage5BModelTypes[];
extern StagePaletteFade g_stage5BPaletteFades[];
extern SmallEntityFunc g_stage5BSmallTypes[];
extern GroupSpawn *g_stage5BSpawnGroups[];
extern SpawnTrigger *g_stage5BSpawnTriggers[];

/* 0x800E701C */
void SetupStage5B(void)
{
    g_actorTypes = g_stage5BActorTypes;
    g_modelTypes = g_stage5BModelTypes;
    g_objectTypes = g_emptyObjectTypes;
    g_unitTypes = g_stage5BUnitTypes;
    g_smallTypes = g_stage5BSmallTypes;
    g_stageSpawnTriggers = g_stage5BSpawnTriggers;
    g_stageSpawnGroups = g_stage5BSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_stage5BPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_stage5BEmptyEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_NONE, 0);
    g_minimapDrawer = DrawMinimapStage59To5B;
}

extern MapTileTextures g_stage5BMapTileTextures;
extern uint32_t g_stage5BFogLevels[];
extern MapRenderSettings g_stage5BAreaDrawSettings[];
extern BackgroundLayerSettings **g_stage5BBackgroundLayers[];
extern uint32_t *g_stage5BBackdrops[];
extern EntitySpawn *g_stage5BAreaEntities[];
extern AreaCamera g_stage5BAreaCameras[];
extern AreaDoor *g_stage5BAreaDoors[];

/* 0x800E710C */
void EnterStage5BArea(int mode)
{
    LoadMapRenderHeader(&g_stage5BMapTileTextures, g_stage5BFogLevels,
                        &g_stage5BAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_stage5BBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage5BBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage5BAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage5BAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareStages59To5BArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_stage5BAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}
