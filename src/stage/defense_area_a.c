#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "background_layer_data.h"
#include "background_layer_sources.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "controller.h"
#include "defense_area_map.h"
#include "defense_area_stage.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_pool_allocation_views.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "manda_ruins_stage.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "message_ids.h"
#include "mother_zone.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

extern StageAreaUpdate g_defenseAreaAAreaScripts[];

extern MapTileTextures g_defenseAreaAMapTileTextures;
extern uint32_t g_defenseAreaAAreaFogLevels[];
extern MapRenderSettings g_defenseAreaAAreaDrawSettings[];
extern BackgroundLayerSettings **g_defenseAreaABackgroundLayers[];
extern uint32_t *g_defenseAreaABackdrops[];
extern EntitySpawn *g_defenseAreaAAreaEntities[];
extern AreaCamera g_defenseAreaAAreaCameras[];
extern AreaDoor *g_defenseAreaAAreaDoors[];

/* 0x800E7594 */
void UpdateDefenseAreaA_Area2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (state->step == 0 && g_playerPosX.parts.units < 1536) {
        state->step = 1;
        if (!IsGameFlagSet(FLAG_DEFENSE_AREA_A_HINT_2A_SHOWN)) {
            SetGameFlag(FLAG_DEFENSE_AREA_A_HINT_2A_SHOWN);
            SpawnElysiumMessageTrigger(0, MESSAGE_DEFENSE_AREA_A_GRAVITY_FIELD);
        }
    }
}

/* 0x800E7620 */
void UpdateDefenseAreaA_Area3(StageEventState *state)
{
    uint32_t i;
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            state->step = 1;
            if (!IsGameFlagSet(FLAG_DEFENSE_AREA_A_AREA5_CLEARED)) {
                SpawnStageEntities(g_defenseAreaAArea3Entities, 3);
                SetGameFlag(FLAG_DOOR_LOCKED(1));
            }
            break;
        case 1:
            break;
        default:
            return;
    }
    if (IsGameFlagSet(FLAG_DEFENSE_AREA_A_AREA3_CLEARED)) {
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        return;
    }
    for (i = 0; i < 3; i++) {
        if (state->entities[i].header->flags & ENTITY_ACTIVE)
            break;
    }
    if (i == 3) {
        SetGameFlag(FLAG_DEFENSE_AREA_A_AREA3_CLEARED);
    }
}

/* 0x800E7740 */
void UpdateDefenseAreaA_Area5(StageEventState *state)
{
    uint32_t i;
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            state->step = 1;
            if (!IsGameFlagSet(FLAG_DEFENSE_AREA_A_AREA5_CLEARED)) {
                SpawnStageEntities(g_defenseAreaAArea5Entities, 3);
                SetGameFlag(FLAG_DOOR_LOCKED(1));
            }
            break;
        case 1:
            break;
        default:
            return;
    }
    if (IsGameFlagSet(FLAG_DEFENSE_AREA_A_AREA5_CLEARED)) {
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        return;
    }
    for (i = 0; i < 3; i++) {
        if (state->entities[i].header->flags & ENTITY_ACTIVE)
            break;
    }
    if (i == 3) {
        SetGameFlag(FLAG_DEFENSE_AREA_A_AREA5_CLEARED);
    }
}

/* 0x800E7860 */
void UpdateDefenseAreaA_Area7(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (state->step == 0) {
        state->step = 1;
        if (IsGameFlagSet(FLAG_LOW_GRAVITY)) {
            ClearGameFlag(FLAG_DOOR_LOCKED(3));
            return;
        }
        SetGameFlag(FLAG_DOOR_LOCKED(3));
    }
}

/* 0x800E7318 */
void PrepareDefenseArea_Area(void)
{
    int i;

    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xFF, 0, 0);
    i = g_defenseAreaCountingGroups[g_currentArea];
    if (i >= 0)
        SpawnCountingGroup(i);
    i = 0;
    do {
        ClearGameFlag(FLAG_DOOR_LOCKED(i));
        i++;
    } while (i < 16);
}

void PrepareDefenseAreaB_Area(void)
{
    int i;

    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xFF, 0, 0);
    i = g_defenseAreaBDefenseAreaCountingGroups[g_currentArea];
    if (i >= 0)
        SpawnCountingGroup(i);
    i = 0;
    do {
        ClearGameFlag(FLAG_DOOR_LOCKED(i));
        i++;
    } while (i < 16);
}

/* 0x800E799C */
void UpdateDefenseAreaA_Area12(StageEventState *state)
{
    EntityHeader *first;
    EntityHeader *second;
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            state->step = 1;
            SpawnStageEntities(g_defenseAreaAArea12Entities, 2);
            SetGameFlag(FLAG_DOOR_LOCKED(1));
        case 1:
            first = state->entities[1].header;
            second = state->entities[2].header;
            if (!(first->flags & ENTITY_ACTIVE) && !(second->flags & ENTITY_ACTIVE)) {
                state->step = 2;
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
            }
            break;
    }
}

/* 0x800E741C */
void UpdateDefenseAreaA_Area0(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            state->step++;
            state->subStep = 20;
            break;
        case 1:
            if (--state->subStep == 0) {
                state->step++;
                if (IsGameFlagSet(FLAG_DEFENSE_AREA_A_HINT_28_SHOWN) == 0) {
                    SetGameFlag(FLAG_DEFENSE_AREA_A_HINT_28_SHOWN);
                    SpawnElysiumMessageTrigger(0, MESSAGE_DEFENSE_AREA_A_SPOTTER);
                }
            }
            break;
    }
}

/* 0x800E74D8 */
void UpdateDefenseAreaA_Area1(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            state->step++;
            state->subStep = 10;
            break;
        case 1:
            if (--state->subStep == 0) {
                state->step++;
                if (IsGameFlagSet(FLAG_DEFENSE_AREA_A_HINT_29_SHOWN) == 0) {
                    SetGameFlag(FLAG_DEFENSE_AREA_A_HINT_29_SHOWN);
                    SpawnElysiumMessageTrigger(0, MESSAGE_DEFENSE_AREA_A_THIN_FLOOR);
                }
            }
            break;
    }
}

/* 0x800E70D8 */
void SetupDefenseAreaA(void)
{
    g_actorTypes = g_defenseAreaAActorTypes;
    g_modelTypes = g_defenseAreaAModelTypes;
    g_objectTypes = g_defenseAreaAObjectTypes;
    g_unitTypes = g_defenseAreaAUnitTypes;
    g_smallTypes = g_defenseAreaASmallTypes;
    g_stageSpawnTriggers = g_defenseAreaASpawnTriggers;
    g_stageSpawnGroups = g_defenseAreaASpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_defenseAreaAPaletteFades;
    g_cellZones = 0;
    ResetSpawners(5);
    g_stageEventScenes = g_defenseAreaAEventScenes;
    g_stageVoiceClips = g_defenseAreaAVoiceClips;
    g_stageVoiceClipsHigh = g_defenseAreaAVoiceClipsHigh;
    SetupStageAudio(MUSIC_DEFENSE_AREA, 1);
    g_stageMapDrawer = DrawMapDefenseArea;
    g_minimapDrawer = DrawMinimapDefenseArea;
}

/* 0x800E7398 */
void UpdateDefenseAreaA(void)
{
    if (IsGameFlagSet(FLAG_HIGH_GRAVITY)) {
        g_player.drag = 12;
    } else if (IsGameFlagSet(FLAG_LOW_GRAVITY)) {
        g_player.drag = -8;
    } else {
        g_player.drag = 0;
    }
    g_defenseAreaAAreaScripts[g_currentArea](&g_stageEventState);
}

/* 0x800E71E8 */
void EnterDefenseAreaA_Area(int mode)
{
    LoadMapRenderHeader(&g_defenseAreaAMapTileTextures, g_defenseAreaAAreaFogLevels,
                        &g_defenseAreaAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_defenseAreaABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_defenseAreaABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_defenseAreaAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_defenseAreaAAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareDefenseArea_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_defenseAreaAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800E793C */
void DefenseAreaA_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E796C */
void DefenseAreaA_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7A58 */
void DefenseAreaA_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7A88 */
void DefenseAreaA_CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7710 */
void CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7830 */
void CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E78DC */
void CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E790C */
void CheckEventSceneRequest5(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}
