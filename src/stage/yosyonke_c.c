#include "area_spawn_scripts.h"
#include "area_transition.h"
#include "background_layer_data.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "yosyonke_c.h"
#include "yosyonke_city.h"

/* 0x800E705C */
void SetupYosyonkeC(void)
{
    g_actorTypes = g_yosyonkeCActorTypes;
    g_modelTypes = g_yosyonkeCModelTypes;
    g_objectTypes = g_yosyonkeCObjectTypes;
    g_unitTypes = g_yosyonkeCUnitTypes;
    g_smallTypes = g_yosyonkeCSmallTypes;
    g_stageSpawnTriggers = g_yosyonkeCSpawnTriggers;
    g_stageSpawnGroups = g_yosyonkeCSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_yosyonkeCEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_YOSYONKE_INDOORS, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapCalinca;
}

/* 0x800E7370 */
void UpdateYosyonkeC_Area1_Story0To1(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeCArea1Actors, 2);
        SpawnStageEntities(g_yosyonkeCArea1Units, 3);
        state->step++;
    }
}

extern MapTileTextures g_yosyonkeCMapTileTextures;
extern uint32_t g_yosyonkeCFogLevels[];
extern MapRenderSettings g_yosyonkeCAreaDrawSettings[];
extern BackgroundLayerSettings **g_yosyonkeCBackgroundLayers[];
extern uint32_t *g_yosyonkeCBackdrops[];
extern EntitySpawn *g_yosyonkeCAreaEntities[];
extern AreaCamera g_yosyonkeCAreaCameras[];
extern AreaDoor *g_yosyonkeCAreaDoors[];

/* 0x800E714C */
void EnterYosyonkeC_Area(int mode)
{
    LoadMapRenderHeader(&g_yosyonkeCMapTileTextures, g_yosyonkeCFogLevels,
                        &g_yosyonkeCAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_yosyonkeCBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_yosyonkeCBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_yosyonkeCAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_yosyonkeCAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareCalincaIslandArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_yosyonkeCAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}

/* 0x800E73CC */
void UpdateYosyonkeC_Area2_Story0To1(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeCArea2Actors, 1);
        SpawnStageEntities(g_yosyonkeCArea2Units, 3);
        state->step++;
    }
}

/* 0x800E74D0 */
void UpdateYosyonkeC_Area2_Story2To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeCArea2Actors, 2);
        SpawnStageEntities(g_yosyonkeCArea2Units, 3);
        state->step++;
    }
}
