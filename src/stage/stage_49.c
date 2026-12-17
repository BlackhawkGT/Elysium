#include "area_transition.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "scene_data.h"
#include "stage_49.h"
#include "message_data.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "stage_39.h"
#include "sound_names.h"

/* 0x800E7270 */
void UpdateStage49(void)
{
    if (IsGameFlagSet(0x5c1)) {
        StartEventScene(EVENT_SCENE_STAGE49);
        return;
    }
    if (IsGameFlagSet(0x5c0))
        StartEventScene(EVENT_SCENE_STAGE49);
}

/* 0x800E7108 */
void EnterStage49Area(int mode)
{
    LoadMapRenderHeader(&g_stage49MapTileTextures, g_stage49AreaFogLevels[g_gameplayState.location.bytes.area],
                        &g_stage49AreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_stage49BackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage49Backdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage49AreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage49AreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_stage49AreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}

extern ActorFunc *g_stage49ActorTypes[];
extern ModelFunc *g_stage49ModelTypes[];
extern GroupSpawn *g_stage49SpawnGroups[];
extern SpawnTrigger *g_stage49SpawnTriggers[];
extern UnitFunc g_stage49UnitTypes[];

/* 0x800E701C */
void SetupStage49(void)
{
    g_actorTypes = g_stage49ActorTypes;
    g_modelTypes = g_stage49ModelTypes;
    g_objectTypes = g_stage49EmptyObjectTypes;
    g_unitTypes = g_stage49UnitTypes;
    g_smallTypes = g_stage49EmptySmallTypes;
    g_stageSpawnTriggers = g_stage49SpawnTriggers;
    g_stageSpawnGroups = g_stage49SpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_stage49EmptyEventScenes;
    g_stageVoiceClips = g_stage49StageVoiceClipList;
    g_stageVoiceClipsHigh = g_stage49EmptyVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
}
