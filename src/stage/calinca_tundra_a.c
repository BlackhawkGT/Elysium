#include "background_layer_data.h"
#include "area_transition.h"
#include "calinca_tundra_stage.h"
#include "callbacks.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "weapon.h"
#include "world_functions.h"
#include "area_camera.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "entity_descriptor_creation.h"
#include "gameplay_state.h"
#include "scene_data.h"
#include "trigger_spawner.h"
#include "area_spawn_scripts.h"
#include "sound_names.h"

/* 0x800E7074 */
void SetupCalincaTundraA(void)
{
    g_actorTypes = g_calincaTundraAActorTypes;
    g_modelTypes = g_calincaTundraAModelTypes;
    g_objectTypes = g_calincaTundraAObjectTypes;
    g_unitTypes = g_calincaTundraAUnitTypes;
    g_smallTypes = g_calincaTundraASmallTypes;
    g_stageSpawnTriggers = 0;
    g_stageSpawnGroups = 0;
    g_stageEncounters = &g_calincaTundraAEncounters;
    g_areaSignals = g_calincaTundraAAreaSignals;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0x12);
    g_stageWalkRoutes = g_calincaTundraAWalkRoutes;
    g_stageEventScenes = g_calincaTundraAEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_CALINCA_TUNDRA, 0x1804);
    g_minimapDrawer = DrawMinimapCalinca;
    g_stageMapDrawer = DrawMapCalinca;
}

extern SmallEntityFunc g_calincaTundraASpawnerStates[];

/* 0x800EE9E0 */
void UpdateCalincaTundraASpawner(SmallEntity *self)
{
    g_calincaTundraASpawnerStates[self->state](self);
}

extern MapTileTextures g_calincaTundraAMapTileTextures;
extern uint32_t g_calincaTundraAAreaFogLevels[];
extern MapRenderSettings g_calincaTundraAAreaDrawSettings[];
extern BackgroundLayerSettings **g_calincaTundraABackgroundLayers[];
extern uint32_t *g_calincaTundraABackdrops[];
extern EntitySpawn *g_calincaTundraAAreaEntities[];
extern AreaCamera g_calincaTundraAAreaCameras[];
extern AreaDoor *g_calincaTundraAAreaDoors[];

/* 0x800E717C */
void EnterCalincaTundraA_Area(int mode)
{
    LoadMapRenderHeader(&g_calincaTundraAMapTileTextures, g_calincaTundraAAreaFogLevels,
                        &g_calincaTundraAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_calincaTundraABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_calincaTundraABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_calincaTundraAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_calincaTundraAAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareCalincaIslandArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaDoors = g_calincaTundraAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
    g_areaZones = 0;
}

/* 0x800E73A8 */
void UpdateCalincaTundraA_Area0_Story15(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_calincaTundraAArea0Story15Entities, 1);
        state->step++;
    }
}

/* 0x800E73FC */
void UpdateCalincaTundraA_Area0_Story16(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_calincaTundraAArea0Story15Entities, 2);
        state->step++;
    }
}

/* 0x800E7450 */
void UpdateCalincaTundraA_Area0_Story17To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_calincaTundraAArea0LateEntities, 1);
        state->step++;
    }
}
