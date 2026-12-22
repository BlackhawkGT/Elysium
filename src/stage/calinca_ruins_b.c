#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "calinca_ruins_stage.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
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
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_runners.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

extern StageAreaUpdate g_calincaRuinsBAreaScripts[];

/* 0x800E7450 */
void UpdateCalincaRuinsB_Area2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (!IsGameFlagSet(ITEM_FLAG_BASE + ITEM_RED_BARRIER_KEY)) {
        if (!IsGameFlagSet(FLAG_CALINCA_RUINS_B_HINT_14_SHOWN)) {
            SetGameFlag(FLAG_CALINCA_RUINS_B_HINT_14_SHOWN);
            SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_B_WEAK_FLOOR);
        }
        if (g_playerPosY.parts.units == 0) {
            if (!IsGameFlagSet(FLAG_CALINCA_RUINS_B_HINT_15_SHOWN)) {
                SetGameFlag(FLAG_CALINCA_RUINS_B_HINT_15_SHOWN);
                SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_B_WAY_UP);
            }
        }
    }
}

/* 0x800E74F4 */
void UpdateCalincaRuinsB_Area3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (!IsGameFlagSet(ITEM_FLAG_BASE + ITEM_RED_BARRIER_KEY)) {
        if (!IsGameFlagSet(FLAG_CALINCA_RUINS_B_HINT_16_SHOWN)) {
            SetGameFlag(FLAG_CALINCA_RUINS_B_HINT_16_SHOWN);
            SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_B_SHOOT_CEILING);
        }
    }
}

/* 0x800E7694 */
void UpdateCalincaRuinsB_Area7(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (!IsGameFlagSet(ITEM_FLAG_BASE + ITEM_RED_BARRIER_KEY)) {
        if (!IsGameFlagSet(FLAG_CALINCA_RUINS_B_HINT_1A_SHOWN)) {
            SetGameFlag(FLAG_CALINCA_RUINS_B_HINT_1A_SHOWN);
            SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_B_MULTIPLE_LEVELS);
        }
    }
}

/* 0x800E7560 */
void UpdateCalincaRuinsB_Area4(StageEventState *state)
{
    short x;
    short z;
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (!IsGameFlagSet(ITEM_FLAG_BASE + ITEM_RED_BARRIER_KEY)) {
        x = g_player.position.components.x.parts.units;
        z = g_player.position.components.z.parts.units;
        if (!IsGameFlagSet(FLAG_CALINCA_RUINS_B_HINT_17_SHOWN)) {
            SetGameFlag(FLAG_CALINCA_RUINS_B_HINT_17_SHOWN);
            SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_B_DOOR_TO_NEXT_AREA);
        }
        if (-1536 < x && x < 2048 && -1536 < z && z < 1536) {
            if (!IsGameFlagSet(FLAG_CALINCA_RUINS_B_HINT_19_SHOWN)) {
                SetGameFlag(FLAG_CALINCA_RUINS_B_HINT_19_SHOWN);
                SpawnCalincaMessageTrigger(0, MESSAGE_CALINCA_RUINS_B_ANOTHER_BARRIER);
            }
        }
    }
}

/* 0x800E70F4 */
void SetupCalincaRuinsB(void)
{
    g_actorTypes = g_calincaRuinsBActorTypes;
    g_modelTypes = g_calincaRuinsBModelTypes;
    g_objectTypes = g_calincaRuinsBObjectTypes;
    g_unitTypes = g_calincaRuinsBUnitTypes;
    g_smallTypes = g_calincaRuinsBSmallTypes;
    g_stageSpawnTriggers = g_calincaRuinsBSpawnTriggers;
    g_stageSpawnGroups = g_calincaRuinsBSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_calincaRuinsBAreaSignals;
    g_stagePaletteFades = g_calincaRuinsBPaletteFades;
    g_cellZones = 0;
    ResetSpawners(4);
    g_stageEventScenes = g_calincaRuinsBEventScenes;
    g_stageEventScene08 = 0;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = g_calincaRuinsBVoiceClipsHigh;
    SetupStageAudio(MUSIC_CALINCA_RUINS, 1);
    g_stageMapDrawer = DrawMapCalincaRuins;
    g_minimapDrawer = DrawMinimapCalincaRuins;
}

/* 0x800E73AC */
void UpdateCalincaRuinsB(void)
{
    StageAreaUpdate *areaScripts = g_calincaRuinsBAreaScripts;
    areaScripts[g_currentArea](&g_stageEventState);
}

/* 0x800E733C */
void PrepareCalincaRuinsB_Area(void)
{
    unsigned flagSet = 0;
    int slot;
    if (IsGameFlagSet(FLAG_CALINCA_RUINS_RED_BARRIER_RELEASED))
        flagSet = 1;
    slot = g_calincaRuinsBAreaCountingGroups[g_currentArea][flagSet];
    if (slot >= 0)
        SpawnCountingGroup(slot);
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(255, 0, 0);
}

/* 0x800E720C */
void EnterCalincaRuinsB_Area(int mode)
{
    LoadMapRenderHeader(&g_calincaRuinsBMapTileTextures, g_calincaRuinsBAreaFogLevels,
                        &g_calincaRuinsBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_calincaRuinsBBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_calincaRuinsBBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_calincaRuinsBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_calincaRuinsBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareCalincaRuinsB_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_calincaRuinsBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800E73F0 */
void CalincaRuinsB_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7420 */
void CalincaRuinsB_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7634 */
void CalincaRuinsB_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7664 */
void CalincaRuinsB_CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7700 */
void CalincaRuinsB_CheckEventSceneRequest5(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7730 */
void CalincaRuinsB_CheckEventSceneRequest6(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7760 */
void CalincaRuinsB_CheckEventSceneRequest7(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7790 */
void CalincaRuinsB_CheckEventSceneRequest8(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}
