#include "background_layer_data.h"
#include "angles.h"
#include "area_signal.h"
#include "area_transition.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "effect_sprite.h"
#include "entity.h"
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
#include "map_piece.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "spawners.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "cavern_stages.h"
#include "effects_small.h"
#include "random.h"
#include "stage_55.h"
#include "manda_ruins_stage.h"
#include "scene_data.h"
#include "sound_names.h"
#include "common_map.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* 0x800E76A8 */
void UpdateGuildRuinsArea6(StageEventState *state)
{
    int areaSignal;
    uint32_t signaled;
    switch (state->step) {
        case 0:
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            state->step++;
            break;
        case 1:
            break;
        default:
            return;
    }
    areaSignal = FindAreaSignal(0x20, 0x15, 3);
    signaled = ReadAreaSignal(areaSignal, SIGNAL_LAST_FRAME);
    if (signaled != 0) {
        Spawner *spawner = &g_spawners.groups[g_spawnerByKind.kind.trigger];
        if (spawner->flagData.bytes.flags == 1) {
            SpawnTriggerGroup(10);
            state->step++;
            return;
        }
        SpawnGroup(spawner, 0, 10);
        state->step++;
    }
}

/* 0x800E7444 */
void UpdateGuildRuins(void)
{
    if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_1))
        g_guildRuinsLayout1AreaUpdates[g_currentArea](&g_stageEventState);
    else if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_2))
        g_guildRuinsLayout2AreaUpdates[g_currentArea](&g_stageEventState);
    else if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_3))
        g_guildRuinsLayout3AreaUpdates[g_currentArea](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E756C */
void UpdateGuildRuinsArea4(StageEventState *state)
{
    if (state->step == 0) {
        unsigned cellIndex;
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        if (IsGameFlagSet(FLAG_GUILD_RUINS_AREA4_BLOCK_DESTROYED)) {
            cellIndex = g_mapCellCountX * (62 - g_mapCellMinZ) + 63;
            cellIndex -= g_mapCellMinX;
            SetMapPieceState(g_mapCells[cellIndex].attribute, 1);
        }
        ++state->step;
    }
    if (!IsGameFlagSet(FLAG_GUILD_RUINS_AREA4_BLOCK_DESTROYED)) {
        unsigned cellIndex;
        cellIndex = g_mapCellCountX * (62 - g_mapCellMinZ) + 63;
        cellIndex -= g_mapCellMinX;
        if ((int16_t)GetMapPieceLife(g_mapCells[cellIndex].attribute) < 0)
            SetGameFlag(FLAG_GUILD_RUINS_AREA4_BLOCK_DESTROYED);
    }
}

/* 0x800E7770 */
void UpdateGuildRuinsArea7(StageEventState *state)
{
    if (state->step == 0) {
        unsigned cellIndex;
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        if (IsGameFlagSet(FLAG_GUILD_RUINS_AREA7_BLOCK_DESTROYED)) {
            cellIndex = g_mapCellCountX * (60 - g_mapCellMinZ) + 65;
            cellIndex -= g_mapCellMinX;
            SetMapPieceState(g_mapCells[cellIndex].attribute, 1);
        }
        ++state->step;
    }
    if (!IsGameFlagSet(FLAG_GUILD_RUINS_AREA7_BLOCK_DESTROYED)) {
        unsigned cellIndex;
        cellIndex = g_mapCellCountX * (60 - g_mapCellMinZ) + 65;
        cellIndex -= g_mapCellMinX;
        if ((int16_t)GetMapPieceLife(g_mapCells[cellIndex].attribute) < 0)
            SetGameFlag(FLAG_GUILD_RUINS_AREA7_BLOCK_DESTROYED);
    }
}

/* 0x800E73F8 */
void PrepareGuildRuinsArea(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xFF, 0, 0);
    if (g_currentArea == 0)
        SetGameFlag(FLAG_GUILD_RUINS_AREA0_VISITED);
}

/* 0x800E74E4 */
void UpdateGuildRuinsArea0(StageEventState *state)
{
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
    ClearGameFlag(FLAG_DOOR_LOCKED(1));
}

/* 0x800E7524 */
void KeepDoorsUnlocked(StageEventState *state)
{
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
}

/* 0x800E750C */
void GuildRuins_KeepDoorsUnlocked(StageEventState *state)
{
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
}

/* 0x800E752C */
void GuildRuins_KeepDoorsUnlocked2(StageEventState *state)
{
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
}

/* 0x800E754C */
void GuildRuins_KeepDoorsUnlocked3(StageEventState *state)
{
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
}

/* 0x800E7688 */
void GuildRuins_KeepDoorsUnlocked4(StageEventState *state)
{
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
}

/* 0x800E7858 */
void RuminoaB_KeepDoorsUnlocked(StageEventState *state)
{
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
}

/* 0x800E7878 */
void RuminoaB_KeepDoorsUnlocked2(StageEventState *state)
{
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
}

/* 0x800E8420 */
void UnlockAllDoors(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E788C */
void GuildRuins_UnlockAllDoors(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E78D4 */
void GuildRuins_UnlockAllDoors2(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E7C1C */
void MandaRuinsC_UnlockAllDoors(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E7C64 */
void MandaRuinsC_UnlockAllDoors2(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E7CAC */
void MandaRuinsC_UnlockAllDoors3(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E7CF4 */
void MandaRuinsC_UnlockAllDoors4(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E7D3C */
void MandaRuinsC_UnlockAllDoors5(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E796C */
void MandaRuinsC_UnlockAllDoors6(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E79B4 */
void MandaRuinsC_UnlockAllDoors7(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        state->step++;
    }
}

/* 0x800E7108 */
void SetupGuildRuins(void)
{
    g_actorTypes = g_guildRuinsActorTypes;
    g_modelTypes = g_guildRuinsModelTypes;
    g_objectTypes = g_guildRuinsObjectTypes;
    g_unitTypes = g_guildRuinsUnitTypes;
    g_smallTypes = g_guildRuinsSmallTypes;
    g_stageEncounters = 0;
    g_areaSignals = g_guildRuinsAreaSignals;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0x11);
    g_stageEventScenes = g_guildRuinsEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_GUILD_RUINS, 1);
    ClearGameFlag(FLAG_RUIN_ENEMY_LAYOUT_1);
    ClearGameFlag(FLAG_RUIN_ENEMY_LAYOUT_2);
    ClearGameFlag(FLAG_RUIN_ENEMY_LAYOUT_3);
    switch (NEXT_RANDOM2() & 3) {
        case 0:
            SetGameFlag(FLAG_RUIN_ENEMY_LAYOUT_1);
            g_stageSpawnTriggers = g_guildRuinsLayout1SpawnTriggers;
            g_stageSpawnGroups = g_guildRuinsLayout1SpawnGroups;
            break;
        case 1:
        case 2:
            SetGameFlag(FLAG_RUIN_ENEMY_LAYOUT_2);
            g_stageSpawnTriggers = g_guildRuinsLayout2SpawnTriggers;
            g_stageSpawnGroups = g_guildRuinsLayout2SpawnGroups;
            break;
        case 3:
            SetGameFlag(FLAG_RUIN_ENEMY_LAYOUT_3);
            g_stageSpawnTriggers = g_guildRuinsSpawnTriggers;
            g_stageSpawnGroups = g_guildRuinsSpawnGroups;
            break;
    }
    g_stageMapDrawer = DrawMapCommon;
    g_minimapDrawer = DrawMinimapGuildAndTutorialRuins;
}

extern MapTileTextures g_guildRuinsMapTileTextures;
extern uint32_t g_guildRuinsFogLevels[];
extern MapRenderSettings g_guildRuinsAreaDrawSettings[];
extern BackgroundLayerSettings **g_guildRuinsBackgroundLayers[];
extern uint32_t *g_guildRuinsBackdrops[];
extern EntitySpawn *g_guildRuinsAreaEntities[];
extern AreaCamera g_guildRuinsAreaCameras[];
extern AreaDoor *g_guildRuinsAreaDoors[];

/* 0x800E72C8 */
void EnterGuildRuinsArea(int mode)
{
    LoadMapRenderHeader(&g_guildRuinsMapTileTextures, g_guildRuinsFogLevels,
                        &g_guildRuinsAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_guildRuinsBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_guildRuinsBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_guildRuinsAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_guildRuinsAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareGuildRuinsArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_guildRuinsAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}
