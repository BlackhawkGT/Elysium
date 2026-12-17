#include "background_layer_data.h"
#include "area_transition.h"
#include "game_functions.h"
#include "game_globals.h"
#include "stage_3a.h"
#include "entity_spawn.h"
#include "flag_names.h"
#include "message_data.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "scene_data.h"
#include "stage_39.h"
#include "sound_names.h"

/* 0x800E7574 */
void UpdateStage3A(void)
{
    if (g_currentArea == 0 && g_stageEventStep == 0) {
        StartEventScene(EVENT_SCENE_STAGE3A);
        g_stageEventStep = 1;
    }
}

extern SceneObjectFunc g_stage3AObjectTypes[];
extern ActorFunc *g_stage3AActorTypes[];
extern ModelFunc *g_stage3AModelTypes[];
extern GroupSpawn *g_stage3ASpawnGroups[];
extern SpawnTrigger *g_stage3ASpawnTriggers[];
extern UnitFunc g_stage3AUnitTypes[];
extern SmallEntityFunc g_stage3ASmallTypes[];

/* 0x800E7328 */
void SetupStage3A(void)
{
    g_actorTypes = g_stage3AActorTypes;
    g_modelTypes = g_stage3AModelTypes;
    g_objectTypes = g_stage3AObjectTypes;
    g_unitTypes = g_stage3AUnitTypes;
    g_smallTypes = g_stage3ASmallTypes;
    g_stageSpawnTriggers = g_stage3ASpawnTriggers;
    g_stageSpawnGroups = g_stage3ASpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_stage3AEmptyEventScenes;
    g_stageVoiceClips = g_stage3AStageVoiceClipList;
    g_stageVoiceClipsHigh = g_stage3AEmptyVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
}

extern MapTileTextures g_stage3AMapTileTextures;
extern uint32_t g_stage3AFogLevels[];
extern MapRenderSettings g_stage3AAreaDrawSettings[];
extern BackgroundLayerSettings **g_stage3ABackgroundLayers[];
extern uint32_t *g_stage3ABackdrops[];
extern EntitySpawn *g_stage3AAreaEntities[];
extern AreaCamera g_stage3AAreaCameras[];
extern AreaDoor *g_stage3AAreaDoors[];

/* 0x800E7414 */
void EnterStage3AArea(int mode)
{
    LoadMapRenderHeader(&g_stage3AMapTileTextures, g_stage3AFogLevels,
                        &g_stage3AAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_stage3ABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage3ABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage3AAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage3AAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaDoors = g_stage3AAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
    g_areaZones = 0;
}
