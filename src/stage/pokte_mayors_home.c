#include "angles.h"
#include "area_transition.h"
#include "background_layer_data.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_runtime_state.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "manda_island_map.h"
#include "map_piece.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "pokte_mayors_home.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "yosyonke_city.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* 0x800E739C */
void UpdatePokteMayorsHome(void)
{
    g_pokteMayorsHomeAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](
        &g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (IsGameFlagSet(FLAG_POKTE_MAYORS_HOME_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_MANDA_2B);
        ClearGameFlag(FLAG_POKTE_MAYORS_HOME_SCENE_REQUESTED);
    }
}

/* 0x800E7130 */
void SetupPokteMayorsHome(void)
{
    g_actorTypes = g_pokteMayorsHomeActorTypes;
    g_modelTypes = g_pokteMayorsHomeModelTypes;
    g_objectTypes = g_pokteMayorsHomeObjectTypes;
    g_unitTypes = g_pokteMayorsHomeUnitTypes;
    g_smallTypes = g_pokteMayorsHomeSmallTypes;
    g_stageSpawnTriggers = g_pokteMayorsHomeSpawnTriggers;
    g_stageSpawnGroups = g_pokteMayorsHomeSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_pokteMayorsHomeEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_POKTE_MAYORS_HOME, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapMandaIsland;
}

/* 0x800E7434 */
void SpawnPokteMayorsHomeEntities(StageEventState *state)
{
    QuizSession *mayorsHome = &g_gameplayMemory.stage.mayorsHome;
    int residentsHome;
    int count;
    if (state->step == 0) {
        residentsHome = g_gameplayState.storyProgress != 4 ? 1 : IsGameFlagSet(FLAG_POKTE_PLAINS_SCENE_14_SEEN) != 0;
        if (residentsHome) {
            for (count = 0; count < 3; count++) {
                mayorsHome->residents[count] = SpawnStageEntity(&g_pokteMayorsHomeResidentSpawns[count]);
            }
            SpawnStageEntity(g_pokteMayorsHomeProps);
        }
        state->step++;
    }
}

extern MapTileTextures g_pokteMayorsHomeMapTileTextures;
extern uint32_t g_pokteMayorsHomeFogLevels[];
extern MapRenderSettings g_pokteMayorsHomeAreaDrawSettings[];
extern BackgroundLayerSettings **g_pokteMayorsHomeBackgroundLayers[];
extern uint32_t *g_pokteMayorsHomeBackdrops[];
extern EntitySpawn *g_pokteMayorsHomeAreaEntities[1];
extern AreaCamera g_pokteMayorsHomeAreaCameras[];
extern AreaDoor *g_pokteMayorsHomeAreaDoors[];

/* 0x800E7220 */
void EnterPokteMayorsHomeArea(int mode)
{
    LoadMapRenderHeader(&g_pokteMayorsHomeMapTileTextures, g_pokteMayorsHomeFogLevels,
                        &g_pokteMayorsHomeAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_pokteMayorsHomeBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_pokteMayorsHomeBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_pokteMayorsHomeAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_pokteMayorsHomeAreaCameras[g_gameplayState.location.bytes.area]);
    PreparePokteMayorsHomeArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_pokteMayorsHomeAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}

/* 0x800E7350 */
void PreparePokteMayorsHomeArea(void)
{
    SetAreaAutoNav(3, g_pokteMayorsHomeAutoNavTargets, g_pokteMayorsHomeAutoNavExits);
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    /* Every byte of the quiz's course, question set, step and phases starts at 0xFF. */
    g_gameplayMemory.stage.words[0] = 0xffffffff;
    g_gameplayMemory.stage.words[1] = 0xffffffff;
}
