#include "area_transition.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "scene_data.h"
#include "stage_1c.h"
#include "message_data.h"
#include "scalar_types.h"
#include "stage_39.h"
#include "sound_names.h"

/* 0x800E713C */
void EnterStage1CArea(int mode)
{
    LoadMapRenderHeader(&g_stage1CMapTileTextures, g_stage1CAreaFogLevels[g_gameplayState.location.bytes.area],
                        &g_stage1CAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_stage1CBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage1CBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage1CAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage1CAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_stage1CAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800E72A4 */
void UpdateStage1C(void)
{
    if (g_currentArea == 0 && g_stageEventStep == 0) {
        StartEventScene(EVENT_SCENE_STAGE1C);
        g_stageEventStep = 1;
    }
}

/* 0x800E7050 */
void SetupStage1C(void)
{
    g_actorTypes = g_stage1CActorTypes;
    g_modelTypes = g_stage1CModelTypes;
    g_objectTypes = g_stage1CObjectTypes;
    g_unitTypes = g_stage1CUnitTypes;
    g_smallTypes = g_stage1CSmallTypes;
    g_stageSpawnTriggers = g_stage1CSpawnTriggers;
    g_stageSpawnGroups = g_stage1CSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_stage1CEmptyEventScenes;
    g_stageVoiceClips = g_stage1CStageVoiceClipList;
    g_stageVoiceClipsHigh = g_stage1CEmptyVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
}
