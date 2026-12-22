#include "angles.h"
#include "area_transition.h"
#include "background_layer_data.h"
#include "callbacks.h"
#include "camera.h"
#include "controller.h"
#include "defense_platform_glow.h"
#include "defense_platform_loading.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "nino_stage_loading.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_49.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

extern MapTileTextures g_defensePlatformCMapTileTextures;
extern uint32_t g_defensePlatformCAreaFogLevels[][32];
extern MapRenderSettings g_defensePlatformCAreaDrawSettings[];
extern BackgroundLayerSettings **g_defensePlatformCBackgroundLayers[];
extern uint32_t *g_defensePlatformCBackdrops[];
extern EntitySpawn *g_defensePlatformCAreaEntities[4];
extern AreaCamera g_defensePlatformCAreaCameras[];
extern AreaDoor *g_defensePlatformCAreaDoors[];

/* 0x800E77DC */
void UpdateDefensePlatformC(void)
{
    StageEventState *state = &g_stageEventState;
    StageAreaUpdate **areaScripts = g_defensePlatformCAreaScripts;
    areaScripts[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](state);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (IsGameFlagSet(FLAG_WEAPON_DEVELOPMENT_REQUESTED)) {
        ClearGameFlag(FLAG_WEAPON_DEVELOPMENT_REQUESTED);
        SetupEventScene(EVENT_SCENE_WEAPON_DEVELOPMENT);
    }
}

/* 0x800E79A4 */
void SpawnDefensePlatformAttachedGlow(const PositionSpot *position)
{
    Unit *unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 6;
        unit->variant = 0;
        unit->phase = 48;
        unit->subPhase = 0;
        *(PositionSpot *)&unit->position = *position;
        unit->spawn.spawnSettings = 0;
    }
}

/* 0x800E7670 */
void EnterDefensePlatformC_Area(int mode)
{
    LoadMapRenderHeader(&g_defensePlatformCMapTileTextures,
                        g_defensePlatformCAreaFogLevels[g_gameplayState.location.bytes.area],
                        &g_defensePlatformCAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_defensePlatformCBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_defensePlatformCBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_defensePlatformCAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_defensePlatformCAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareNinoIslandArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_defensePlatformCAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}

/* 0x800E7494 */
void SetupDefensePlatformC(void)
{
    int music;
    g_actorTypes = g_defensePlatformCActorTypes;
    g_modelTypes = g_defensePlatformCModelTypes;
    g_objectTypes = g_defensePlatformCObjectTypes;
    g_unitTypes = g_defensePlatformCUnitTypes;
    g_smallTypes = g_defensePlatformCSmallTypes;
    g_stageSpawnTriggers = g_defensePlatformCSpawnTriggers;
    g_stageSpawnGroups = g_defensePlatformCSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageWalkRoutes = g_defensePlatformCWalkRoutes;
    g_stageEventScenes = g_defensePlatformCEventScenes;
    g_stageEventScene30 = RunDefensePlatformCState;
    g_stageVoiceClips = g_defensePlatformCVoiceClips;
    g_stageVoiceClipsHigh = g_defensePlatformCVoiceClipsHigh;
    music = MUSIC_NINO_ISLAND;
    if (g_gameplayState.location.bytes.area <= 1u) {
        switch (g_gameplayState.storyProgress) {
            case 6:
                if (!IsGameFlagSet(FLAG_NINO_BATTLE_OVER) &&
                    (IsGameFlagSet(FLAG_NINO_BATTLE_STARTED) || (IsGameFlagSet(0x580) && IsGameFlagSet(0x581))))
                    music = MUSIC_NINO_ISLAND_BATTLE;
                break;
            case 9:
                if (IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED) && !IsGameFlagSet(FLAG_NINO_ROOF_COUNTER_FULL))
                    music = MUSIC_NINO_ISLAND_BATTLE;
                break;
        }
        SetupStageAudio(music, 0);
    } else
        SetupStageAudio(MUSIC_NONE, 0);
    g_minimapDrawer = DrawMinimapNinoIsland;
    g_stageMapDrawer = DrawMapNinoIsland;
}

/* 0x800E7AF8 */
void UpdateDefensePlatformC_Area3(StageEventState *state)
{
    if (state->step == 0) {
        if (!IsGameFlagSet(FLAG_NINO_BATTLE_STARTED)) {
            SetGameFlag(FLAG_NINO_BATTLE_STARTED);
            StartEventScene(EVENT_SCENE_NINO_32);
            state->step++;
        }
    }
}

/* 0x800E7BD4 */
void UpdateDefensePlatformC_RuminoaCity_Story9(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        STAGE_EVENT_SET_STEP(state, 1);
    }
    if (IsGameFlagSet(0x38))
        SetGameFlag(FLAG_RUMINOA_B_AREA3_PIG_SPAWNS);
}

/* 0x800E7C94 */
void UpdateDefensePlatformC_RuminoaCity_Story10To20(StageEventState *state)
{
    int flagSet;
    if (state->step == 0) {
        state->step = 1;
        flagSet = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_REBREATHER);
        if (flagSet != 0) {
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
        }
    }
    flagSet = IsGameFlagSet(0x38);
    if (flagSet != 0) {
        SetGameFlag(FLAG_RUMINOA_B_AREA3_PIG_SPAWNS);
    }
}

/* 0x800E7A14 */
void UpdateDefensePlatformC_RuminoaCity_Story6To8(StageEventState *state)
{
    switch (state->step) {
        case 0:
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            if (IsGameFlagSet(FLAG_NINO_BATTLE_STARTED) == 0) {
                *(uint32_t *)state = 1;
            } else {
                *(uint32_t *)state = 2;
            }
            break;
        case 1:
            if (state->phase == 0 && IsGameFlagSet(0x580) && IsGameFlagSet(0x581) && g_eventScene.flags == 0 &&
                g_dialogueEvent.active == 0) {
                SetGameFlag(FLAG_NINO_BATTLE_STARTED);
                StartEventScene(EVENT_SCENE_NINO_32);
                state->phase = 1;
            }
            break;
        /* Any number above 1 compiles the same here. */
        case 2:
            break;
    }
}

/* 0x800E7874 */
void UpdateDefensePlatformC_Area0_Story6(StageEventState *state)
{
    int flagSet;
    if (state->step == 0) {
        state->step = 1;
        SpawnStageEntity(&g_defensePlatformCArea0Actors[0]);
        SpawnStageEntity(&g_defensePlatformCArea0Actors[1]);
        SpawnStageEntity(&g_defensePlatformCArea0Actors[2]);
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        ClearGameFlag(FLAG_DOOR_LOCKED(4));
        ClearGameFlag(FLAG_DOOR_LOCKED(5));
        SetGameFlag(FLAG_DOOR_LOCKED(1));
        SetGameFlag(FLAG_DOOR_LOCKED(2));
        SetGameFlag(FLAG_DOOR_LOCKED(3));
        flagSet = IsGameFlagSet(FLAG_NINO_SHIP_DOCK_BATTLE_WON);
        if (flagSet == 0) {
            flagSet = IsGameFlagSet(FLAG_DEFENSE_PLATFORM_A_BATTLE_WON);
            if (flagSet != 0) {
                SetGameFlag(FLAG_DOOR_LOCKED(1));
                SetGameFlag(FLAG_DOOR_LOCKED(2));
                ClearGameFlag(FLAG_DOOR_LOCKED(3));
                SpawnDefensePlatformAttachedGlow(&g_defensePlatformCAttachedGlowSpot3);
                return;
            }
            flagSet = IsGameFlagSet(FLAG_DEFENSE_PLATFORM_B_BATTLE_WON);
            if (flagSet != 0) {
                SetGameFlag(FLAG_DOOR_LOCKED(1));
                ClearGameFlag(FLAG_DOOR_LOCKED(2));
                SetGameFlag(FLAG_DOOR_LOCKED(3));
                SpawnDefensePlatformAttachedGlow(&g_defensePlatformCAttachedGlowSpot2);
                return;
            }
            flagSet = IsGameFlagSet(FLAG_NINO_BATTLE_STARTED);
            if (flagSet != 0) {
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
                SetGameFlag(FLAG_DOOR_LOCKED(2));
                SetGameFlag(FLAG_DOOR_LOCKED(3));
                SpawnDefensePlatformAttachedGlow(&g_defensePlatformCAttachedGlowSpot1);
            }
        }
    }
}

/* 0x800E7C2C */
void UpdateDefensePlatformC_Area0_Story10To20(StageEventState *state)
{
    if (state->step == 0) {
        state->step = 1;
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        SetGameFlag(FLAG_DOOR_LOCKED(1));
        SetGameFlag(FLAG_DOOR_LOCKED(2));
        ClearGameFlag(FLAG_DOOR_LOCKED(3));
        SetGameFlag(FLAG_DOOR_LOCKED(4));
        ClearGameFlag(FLAG_DOOR_LOCKED(5));
        SpawnDefensePlatformAttachedGlow(&g_defensePlatformCAttachedGlowSpot3);
    }
}

/* 0x800E7B60 */
void UpdateDefensePlatformC_Area0_Story7To9(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        SetGameFlag(FLAG_DOOR_LOCKED(1));
        SetGameFlag(FLAG_DOOR_LOCKED(2));
        ClearGameFlag(FLAG_DOOR_LOCKED(3));
        ClearGameFlag(FLAG_DOOR_LOCKED(4));
        ClearGameFlag(FLAG_DOOR_LOCKED(5));
        SpawnDefensePlatformAttachedGlow(&g_defensePlatformCAttachedGlowSpot3);
        state->step = 1;
    }
}
