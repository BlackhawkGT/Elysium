#include "area_transition.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"
#include "flutter_stages.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "sound_names.h"
#include "stage_01.h"
#include "trigger_spawner.h"

/* 0x800E7054 */
void SetupStage01(void)
{
    g_actorTypes = g_stage01ActorTypes;
    g_modelTypes = g_stage01ModelTypes;
    g_objectTypes = g_stage01ObjectTypes;
    g_unitTypes = g_stage01UnitTypes;
    g_smallTypes = g_stage01SmallTypes;
    g_stageSpawnTriggers = g_stage01SpawnTriggers;
    g_stageSpawnGroups = g_stage01SpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_stage01EventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_WORLD_MAP, 0);
}

/* 0x800E7130 */
void EnterStage01Area(int mode)
{
    LoadMapRenderHeader(&g_stage01MapTileTextures, g_stage01FogLevels,
                        &g_stage01AreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_stage01BackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage01Backdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage01AreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage01AreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    SelectSpecialWeaponMode(0);
}

/* 0x800E7270 */
void UpdateStage01(void)
{
    if (g_stageEventStep == 0) {
        StartEventScene(EVENT_SCENE_STAGE01);
        g_stageEventStep++;
    }
}
