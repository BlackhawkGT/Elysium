#include "area_transition.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "scene_event_runners.h"
#include "stage_02.h"
#include "trigger_spawner.h"
#include "sound_names.h"

/* 0x800E712C */
void SetupStage02(void)
{
    g_actorTypes = g_stage02ActorTypes;
    g_modelTypes = g_stage02ModelTypes;
    g_objectTypes = g_stage02ObjectTypes;
    g_unitTypes = g_stage02UnitTypes;
    g_smallTypes = g_stage02SmallTypes;
    g_stageSpawnTriggers = g_stage02SpawnTriggers;
    g_stageSpawnGroups = g_stage02SpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_stage02PaletteFades;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_stage02EventScenes;
    g_stageEventScene08 = 0;
    g_stageVoiceClips = g_stage02VoiceClips;
    g_stageVoiceClipsHigh = g_stage02VoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
}

/* 0x800E7338 */
void DisableAutoNav(void)
{
    SetAreaAutoNav(0xff, 0, 0);
}

/* 0x800E73A4 */
void UpdateStage02Area0(StageEventState *state)
{
    if (state->step == 0) {
        StartEventScene(EVENT_SCENE_STAGE02);
        state->step++;
    }
}

/* 0x800E7228 */
void EnterStage02Area(int mode)
{
    LoadMapRenderHeader(&g_stage02MapTileTextures, g_stage02FogLevels,
                        &g_stage02AreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_stage02BackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage02Backdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage02AreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage02AreaCameras[g_gameplayState.location.bytes.area]);
    DisableAutoNav();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    SelectSpecialWeaponMode(0);
}

/* 0x800E7360 */
void UpdateStage02(void)
{
    StageAreaUpdate *areaScripts = g_stage02AreaUpdates;
    areaScripts[g_currentArea](&g_stageEventState);
}
