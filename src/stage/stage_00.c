#include "area_transition.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "stage_00.h"
#include "trigger_spawner.h"
#include "sound_names.h"

/* 0x800E706C */
void SetupStage00(void)
{
    g_actorTypes = g_stage00ActorTypes;
    g_modelTypes = g_stage00ModelTypes;
    g_objectTypes = g_stage00ObjectTypes;
    g_unitTypes = g_stage00UnitTypes;
    g_smallTypes = g_stage00SmallTypes;
    g_stageSpawnTriggers = g_stage00SpawnTriggers;
    g_stageSpawnGroups = g_stage00SpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(1);
    g_stageEventScenes = g_stage00EventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_NONE, 0);
}

/* 0x800E7148 */
void EnterStage00Area(int mode)
{
    LoadMapRenderHeader(&g_stage00MapTileTextures, g_stage00AreaFogLevels[g_gameplayState.location.bytes.area],
                        &g_stage00AreaDrawSettings[g_gameplayState.location.bytes.area]);
    if (g_gameplayState.location.bytes.area == 1)
        BuildMapRenderStreams(g_stage00Area1MapAnimationSequences, (void *)g_stage00Area1MapAnimations);
    SetupBackgroundLayers(g_stage00BackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage00Backdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage00AreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage00AreaCameras[g_gameplayState.location.bytes.area]);
    DisableAutoNav();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    SelectSpecialWeaponMode(1);
}
