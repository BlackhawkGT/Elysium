#include "angles.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "stage_03.h"
#include "trigger_spawner.h"
#include "sound_names.h"

/* 0x800E71F4 */
void SetupStage03(void)
{
    unsigned i;
    g_actorTypes = g_stage03ActorTypes;
    g_modelTypes = g_stage03ModelTypes;
    g_objectTypes = g_stage03ObjectTypes;
    g_unitTypes = g_stage03UnitTypes;
    g_smallTypes = g_stage03SmallTypes;
    g_stageSpawnTriggers = g_stage03SpawnTriggers;
    g_stageSpawnGroups = g_stage03SpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_stage03PaletteFades;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_stage03EventScenes;
    g_stageVoiceClips = g_stage03StageVoiceClipList;
    g_stageVoiceClipsHigh = g_stageVoiceClipListHigh;
    SetupStageAudio(MUSIC_NONE, 0);
    /* One turn of the sine wave in 256 steps, scaled to -51..51. As bytes, the negative values become 205 to 255. */
    for (i = 0; i < 256; ++i)
        ((uint8_t *)g_lightPattern)[i] = rcossin_tbl[(i * 16 & ANGLE_MASK) * 2] / 80;
}

/* 0x800E734C */
void EnterStage03Area(int mode)
{
    LoadMapRenderHeader(&g_stage03MapTileTextures, g_stage03FogLevels,
                        &g_stage03AreaDrawSettings[g_gameplayState.location.bytes.area]);
    if (g_gameplayState.location.bytes.area == 1)
        BuildMapRenderStreams(g_stage03Area1MapAnimationSequences, (void *)g_stage03Area1MapAnimations);
    SetupBackgroundLayers(g_stage03BackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage03Backdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage03AreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage03AreaCameras[g_gameplayState.location.bytes.area]);
    DisableAutoNav();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    SelectSpecialWeaponMode(0);
}

/* 0x800E74A8 */
void UpdateStage03(void)
{
    if (g_currentArea == 0 && g_stageEventStep == 0) {
        StartEventScene(EVENT_SCENE_STAGE03);
        g_stageEventStep = 1;
    }
}
