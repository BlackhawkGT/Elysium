#include "background_layer_data.h"
#include "area_transition.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "message_data.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "scene_data.h"
#include "stage_39.h"
#include "sound_names.h"

/* 0x800E73CC */
void UpdateStage53Area0(StageEventState *state)
{
    if (state->step == 0) {
        if (!IsGameFlagSet(FLAG_STAGE53_SCENE_60_SEEN)) {
            StartEventScene(EVENT_SCENE_STAGE53_60);
            SetGameFlag(FLAG_STAGE53_SCENE_60_SEEN);
        }
        state->step++;
    }
}

/* 0x800E742C */
void UpdateStage53Area1(StageEventState *state)
{
    if (state->step == 0) {
        if (!IsGameFlagSet(FLAG_STAGE53_SCENE_61_SEEN)) {
            StartEventScene(EVENT_SCENE_STAGE53_61);
            SetGameFlag(FLAG_STAGE53_SCENE_61_SEEN);
            state->step++;
            return;
        }
        if (!IsGameFlagSet(FLAG_STAGE53_SCENE_62_SEEN)) {
            StartEventScene(EVENT_SCENE_STAGE53_62);
            SetGameFlag(FLAG_STAGE53_SCENE_62_SEEN);
        }
        state->step++;
    }
}

extern ActorFunc *g_stage53ActorTypes[];
extern ActorFunc *g_stage5301Stage53ActorTypes[];
extern ModelFunc *g_stage53ModelTypes[];
extern GroupSpawn *g_stage53SpawnGroups[];
extern SpawnTrigger *g_stage53SpawnTriggers[];
extern SceneObjectFunc g_stage53ObjectTypes[];
extern SmallEntityFunc g_stage53SmallTypes[];
extern UnitFunc g_stage53UnitTypes[];

/* 0x800E7120 */
void SetupStage53(void)
{
    g_actorTypes = g_stage53ActorTypes;
    g_modelTypes = g_stage53ModelTypes;
    g_objectTypes = g_stage53ObjectTypes;
    g_unitTypes = g_stage53UnitTypes;
    g_smallTypes = g_stage53SmallTypes;
    g_stageSpawnTriggers = g_stage53SpawnTriggers;
    g_stageSpawnGroups = g_stage53SpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_stage53EventScenes;
    g_stageVoiceClips = g_stage53StageVoiceClipList;
    g_stageVoiceClipsHigh = g_emptyVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
}

void SetupStage53_Stage5301(void)
{
    g_actorTypes = g_stage5301Stage53ActorTypes;
    g_modelTypes = g_stage53ModelTypes;
    g_objectTypes = g_stage53ObjectTypes;
    g_unitTypes = g_stage53UnitTypes;
    g_smallTypes = g_stage53SmallTypes;
    g_stageSpawnTriggers = g_stage53SpawnTriggers;
    g_stageSpawnGroups = g_stage53SpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_stage53EventScenes;
    g_stageVoiceClips = g_stage53StageVoiceClipList;
    g_stageVoiceClipsHigh = g_emptyVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
}

extern MapTileTextures g_stage53MapTileTextures;
extern uint8_t g_stage53AreaFogLevels[][128];
extern MapRenderSettings g_stage53AreaDrawSettings[];
extern BackgroundLayerSettings **g_stage53BackgroundLayers[];
extern uint32_t *g_stage53Backdrops[];
extern EntitySpawn *g_stage53AreaEntities[];
extern AreaCamera g_stage53AreaCameras[];
extern AreaDoor *g_stage53AreaDoors[];

/* 0x800E720C */
void EnterStage53Area(int mode)
{
    LoadMapRenderHeader(&g_stage53MapTileTextures, g_stage53AreaFogLevels[g_gameplayState.location.bytes.area],
                        &g_stage53AreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_stage53BackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage53Backdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage53AreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage53AreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_stage53AreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}
