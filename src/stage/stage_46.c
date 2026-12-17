#include "background_layer_data.h"
#include "area_transition.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "stage_46.h"
#include "scene_data.h"
#include "yosyonke_city.h"
#include "sound_names.h"
#include "game_bin_gameplay.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* 0x800E7418 */
void UpdateStage46Area0(StageEventState *state)
{
    if (!IsGameFlagSet(FLAG_STAGE46_SCENE_SEEN)) {
        IncrementSceneCommandCounter();
        StartEventScene(EVENT_SCENE_STAGE46_31);
        SetGameFlag(FLAG_STAGE46_SCENE_SEEN);
    }
}

/* 0x800E715C */
void SetupStage46(void)
{
    g_actorTypes = g_stage46ActorTypes;
    g_modelTypes = g_stage46ModelTypes;
    g_objectTypes = g_stage46ObjectTypes;
    g_unitTypes = g_stage46UnitTypes;
    g_smallTypes = g_stage46SmallTypes;
    g_stageSpawnTriggers = g_stage46SpawnTriggers;
    g_stageSpawnGroups = g_stage46SpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_stage46EventScenes;
    g_stageVoiceClips = g_stage46VoiceClips;
    g_stageVoiceClipsHigh = g_stage46VoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0x20);
}

/* 0x800E7468 */
void UpdateStage46Area3(StageEventState *state)
{
    g_playerLife = 0;
    if (!state->step) {
        StartEventScene(EVENT_SCENE_STAGE46_3C);
        state->step = 1;
    }
}

extern MapTileTextures g_stage46MapTileTextures;
extern uint32_t g_stage46FogLevels[];
extern MapRenderSettings g_stage46AreaDrawSettings[];
extern BackgroundLayerSettings **g_stage46BackgroundLayers[];
extern uint32_t *g_stage46Backdrops[];
extern EntitySpawn *g_stage46AreaEntities[];
extern AreaCamera g_stage46AreaCameras[];
extern AreaDoor *g_stage46AreaDoors[];

/* 0x800E7248 */
void EnterStage46Area(int mode)
{
    LoadMapRenderHeader(&g_stage46MapTileTextures, g_stage46FogLevels,
                        &g_stage46AreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_stage46BackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage46Backdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage46AreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage46AreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_stage46AreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}
