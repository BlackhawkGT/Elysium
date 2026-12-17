#include "angles.h"
#include "area_transition.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "icefield_stage.h"
#include "map_streams.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "world_functions.h"
#include "scene_data.h"
#include "sound_names.h"
#include "trigger_spawner.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* 0x800E72F4 */
void SetupIcefieldB(void)
{
    unsigned i;
    g_actorTypes = g_icefieldBActorTypes;
    g_modelTypes = g_icefieldBModelTypes;
    g_objectTypes = g_icefieldBObjectTypes;
    g_unitTypes = g_icefieldBUnitTypes;
    g_smallTypes = g_icefieldBSmallTypes;
    g_stageSpawnTriggers = g_icefieldBSpawnTriggers;
    g_stageSpawnGroups = g_icefieldBSpawnGroups;
    g_stageEncounters = &g_icefieldBEncounters;
    g_areaSignals = g_icefieldBAreaSignals;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0x10);
    g_stageEventScenes = g_icefieldBEventScenes;
    g_stageVoiceClips = g_icefieldBVoiceClips;
    g_stageVoiceClipsHigh = g_icefieldBVoiceClipsHigh;
    if (g_storyProgress <= 1u) {
        SetupStageAudio(0x1D, AUDIO_MODE_EXTRA_EFFECT_VOICE);
        PlaySoundAlways(SOUND_ICEFIELD_AMBIENCE);
    } else
        SetupStageAudio(0x20, AUDIO_MODE_EXTRA_EFFECT_VOICE);
    for (i = 0; i < 256; ++i)
        ((uint8_t *)g_lightPattern)[i] = rcossin_tbl[(i * 16 & ANGLE_MASK) * 2] / 80;
    g_minimapDrawer = DrawMinimapForbiddenIsland;
    g_stageMapDrawer = DrawMapForbiddenIsland;
}

/* 0x800E749C */
void EnterIcefieldB_Area(int mode)
{
    void *resource;
    LoadMapRenderHeader(&g_icefieldAMapTileTextures, g_icefieldBFogLevels,
                        &g_icefieldBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_icefieldBBackgroundLayers[g_gameplayState.location.bytes.area]);
    if (g_gameplayState.storyProgress <= 1u)
        resource = g_icefieldBOpeningBackdrops[g_gameplayState.location.bytes.area];
    else
        resource = g_icefieldBBackdrops[g_gameplayState.location.bytes.area];
    SetBackgroundGradient(resource);
    SpawnAreaEntities((const struct Descriptor *)g_icefieldBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_icefieldBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareIcefieldB_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_icefieldBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}
