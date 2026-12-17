#include "background_layer_data.h"
#include "area_transition.h"
#include "entity_spawn.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "cavern_stages.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "map_piece.h"
#include "random.h"
#include "state_tables.h"
#include "world_functions.h"
#include "gameplay_state.h"
#include "scene_data.h"
#include "stage_functions.h"
#include "area_camera.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "entity_descriptor_creation.h"
#include "stage_loading.h"
#include "trigger_spawner.h"
#include "sound_names.h"
#include "kito_caverns_map.h"
#include "main_resource_bits.h"

/* 0x800E7710 */
void UpdateKitoCavernsArea7(StageEventState *state)
{
    int flagSet;
    if (state->step == 0) {
        SpawnTriggerGroup(7);
        flagSet = IsGameFlagSet(FLAG_KITO_CAVERNS_MIROC_APPEARS);
        if (flagSet != 0) {
            flagSet = IsStageFlagSet(STAGE_FLAG_KITO_CAVERNS_AREA7_MIROC_DEFEATED);
            if (flagSet == 0) {
                SpawnTrackedActor(&g_kitoCavernsArea7Miroc);
            }
        }
        state->step++;
    }
    flagSet = IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED);
    if (flagSet != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E78B8 */
void UpdateKitoCavernsArea11(StageEventState *state)
{
    int flagSet;
    switch (state->step) {
        case 0:
            flagSet = IsGameFlagSet(FLAG_KITO_CAVERNS_SHARUKURUSUS_BEATEN);
            if (flagSet == 0) {
                SpawnStageEntities(g_kitoCavernsArea11Sharukurusus, 2);
                SetGameFlag(FLAG_ALL_DOORS_LOCKED);
                state->step = 1;
                break;
            }
            state->step = 2;
            break;
        case 1:
            if ((state->entities[0].header->flags & ENTITY_ACTIVE) != 0 ||
                (state->entities[1].header->flags & ENTITY_ACTIVE) != 0) {
                break;
            }
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            SetGameFlag(FLAG_KITO_CAVERNS_SHARUKURUSUS_BEATEN);
            state->step = 2;
            break;
    }
    flagSet = IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED);
    if (flagSet != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E73E0 */
void PrepareKitoCavernsArea(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xFF, 0, 0);
    if (g_currentArea == 0)
        SetGameFlag(FLAG_KITO_CAVERNS_AREA0_VISITED);
}

/* 0x800E77F8 */
void UpdateKitoCavernsArea9(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(9);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7858 */
void UpdateKitoCavernsArea10(StageEventState *state)
{
    if (state->step == 0) {
        SpawnTriggerGroup(10);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7990 */
void UpdateKitoCavernsArea12(StageEventState *state)
{
    if (state->step == 0 && !IsGameFlagSet(FLAG_KITO_CAVERNS_TREASURE_TAKEN)) {
        SpawnStageEntities(g_kitoCavernsArea12FloatingTreasure, 1);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E70A8 */
void SetupKitoCaverns(void)
{
    g_actorTypes = g_kitoCavernsActorTypes;
    g_modelTypes = g_kitoCavernsModelTypes;
    g_objectTypes = g_kitoCavernsObjectTypes;
    g_unitTypes = g_kitoCavernsUnitTypes;
    g_smallTypes = g_kitoCavernsSmallTypes;
    ClearGameFlag(FLAG_RUIN_ENEMY_LAYOUT_1);
    ClearGameFlag(FLAG_RUIN_ENEMY_LAYOUT_2);
    ClearGameFlag(FLAG_RUIN_ENEMY_LAYOUT_3);
    if (!(NEXT_RANDOM2() & 3))
        SetGameFlag(FLAG_KITO_CAVERNS_MIROC_APPEARS);
    else
        ClearGameFlag(FLAG_KITO_CAVERNS_MIROC_APPEARS);
    switch (NEXT_RANDOM2() & 3) {
        case 1:
            SetGameFlag(FLAG_RUIN_ENEMY_LAYOUT_1);
            g_stageSpawnTriggers = g_kitoCavernsSpawnTriggers;
            g_stageSpawnGroups = g_kitoCavernsSpawnGroups;
            break;
        case 2:
            SetGameFlag(FLAG_RUIN_ENEMY_LAYOUT_2);
            g_stageSpawnTriggers = g_kitoCavernsSpawnTriggers;
            g_stageSpawnGroups = g_kitoCavernsLayout2SpawnGroups;
            break;
        default:
            SetGameFlag(FLAG_RUIN_ENEMY_LAYOUT_3);
            g_stageSpawnTriggers = g_kitoCavernsSpawnTriggers;
            g_stageSpawnGroups = g_kitoCavernsLayout3SpawnGroups;
            break;
    }
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_kitoCavernsPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0x15);
    g_stageEventScenes = g_kitoCavernsEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_KITO_CAVERNS, 1);
    g_stageMapDrawer = DrawMapKitoCaverns;
    g_minimapDrawer = DrawMinimapKitoCaverns;
}

extern StageAreaUpdate g_kitoCavernsAreaUpdates[];

/* 0x800E742C */
void UpdateKitoCaverns(void)
{
    g_kitoCavernsAreaUpdates[g_currentArea](&g_stageEventState);
}

extern MapTileTextures g_kitoCavernsMapTileTextures;
extern uint32_t g_kitoCavernsFogLevels[];
extern MapRenderSettings g_kitoCavernsAreaDrawSettings[];
extern BackgroundLayerSettings **g_kitoCavernsBackgroundLayers[];
extern uint32_t *g_kitoCavernsBackdrops[];
extern EntitySpawn *g_kitoCavernsAreaEntities[];
extern AreaCamera g_kitoCavernsAreaCameras[];
extern AreaDoor *g_kitoCavernsAreaDoors[];

/* 0x800E72B0 */
void EnterKitoCavernsArea(int mode)
{
    LoadMapRenderHeader(&g_kitoCavernsMapTileTextures, g_kitoCavernsFogLevels,
                        &g_kitoCavernsAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_kitoCavernsBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_kitoCavernsBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_kitoCavernsAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_kitoCavernsAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareKitoCavernsArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_kitoCavernsAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}
