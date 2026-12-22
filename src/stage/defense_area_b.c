#include "angles.h"
#include "area_transition.h"
#include "background_layer_data.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "defense_area_map.h"
#include "defense_area_stage.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "manda_ruins_stage.h"
#include "map_piece.h"
#include "message_functions.h"
#include "mother_zone.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* clang-format off */
/* 0x80104050 */
EntitySpawn g_defenseAreaBArea10Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x7F, 0, 0, 0, { 0, 0, 0, 0 }, -1024, 0, 1024, 3584 }, /* Harin */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x7F, 0, 0, 0, { 0, 0, 0, 0 },   512, 0, -512, 1536 }, /* Harin */
};
/* clang-format on */

extern StageAreaUpdate g_defenseAreaBAreaScripts[];

extern MapTileTextures g_defenseAreaBMapTileTextures;
extern uint32_t g_defenseAreaBAreaFogLevels[];
extern MapRenderSettings g_defenseAreaBAreaDrawSettings[];
extern BackgroundLayerSettings **g_defenseAreaBBackgroundLayers[];
extern uint32_t *g_defenseAreaBBackdrops[];
extern EntitySpawn *g_defenseAreaBAreaEntities[];
extern AreaCamera g_defenseAreaBAreaCameras[];
extern AreaDoor *g_defenseAreaBAreaDoors[];

/* 0x800E7614 */
void UpdateDefenseAreaB_Area4(StageEventState *state)
{
    uint32_t i;
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            state->step = 1;
            if (!IsGameFlagSet(FLAG_DEFENSE_AREA_B_AREA4_CLEARED)) {
                SpawnStageEntities(g_defenseAreaBArea4Entities, 4);
                SetGameFlag(FLAG_DOOR_LOCKED(1));
            }
            break;
        case 1:
            break;
        default:
            return;
    }
    if (IsGameFlagSet(FLAG_DEFENSE_AREA_B_AREA4_CLEARED)) {
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        return;
    }
    for (i = 0; i < 4; i++) {
        if (state->entities[i].header->flags & ENTITY_ACTIVE)
            break;
    }
    if (i == 4) {
        SetGameFlag(FLAG_DEFENSE_AREA_B_AREA4_CLEARED);
    }
}

/* 0x800E7734 */
void UpdateDefenseAreaB_Area6(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (state->step == 0) {
        state->step = 1;
        if (!IsGameFlagSet(FLAG_DEFENSE_AREA_B_AREA7_CLEARED)) {
            SetGameFlag(0x684);
        }
    }
}

/* 0x800E786C */
void UpdateDefenseAreaB_Area8(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (IsGameFlagSet(FLAG_LOW_GRAVITY)) {
        ClearGameFlag(FLAG_DOOR_LOCKED(4));
        return;
    }
    SetGameFlag(FLAG_DOOR_LOCKED(4));
}

/* 0x800E7A48 */
void UpdateDefenseAreaB_Area14(StageEventState *state)
{
    uint32_t i;
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            if (!IsGameFlagSet(FLAG_DEFENSE_AREA_B_AREA14_CLEARED)) {
                if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_GIANT_REFRACTOR)) {
                    state->step = 1;
                    SpawnStageEntities(g_defenseAreaBArea14Entities, 4);
                    SetGameFlag(FLAG_DOOR_LOCKED(1));
                }
            }
            break;
        case 1:
            break;
        default:
            return;
    }
    if (IsGameFlagSet(FLAG_DEFENSE_AREA_B_AREA14_CLEARED)) {
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        return;
    }
    for (i = 0; i < 4; i++) {
        if ((state->entities[i].header != 0 ? state->entities[i].header->flags : 3) & ENTITY_ACTIVE)
            break;
    }
    if (i == 4) {
        SetGameFlag(FLAG_DEFENSE_AREA_B_AREA14_CLEARED);
    }
}

/* 0x800E78FC */
void UpdateDefenseAreaB_Area10(StageEventState *state)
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
            SpawnStageEntities(g_defenseAreaBArea10Entities, 2);
            SetGameFlag(FLAG_DOOR_LOCKED(1));
        case 1:
            first = state->entities[0].header;
            second = state->entities[1].header;
            if (!(first->flags & ENTITY_ACTIVE) && !(second->flags & ENTITY_ACTIVE)) {
                state->step = 1;
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
            }
            break;
    }
}

/* 0x800E77A0 */
void UpdateDefenseAreaB_Area7(StageEventState *state)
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
            SpawnStageEntities(g_defenseAreaBArea7Entities, 2);
            SetGameFlag(FLAG_DOOR_LOCKED(1));
        case 1:
            first = state->entities[0].header;
            second = state->entities[1].header;
            if (!(first->flags & ENTITY_ACTIVE) && !(second->flags & ENTITY_ACTIVE)) {
                state->step = 1;
                SetGameFlag(FLAG_DEFENSE_AREA_B_AREA7_CLEARED);
                ClearGameFlag(0x684);
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
            }
            break;
    }
}

/* 0x800E74D0 */
void UpdateDefenseAreaB_Area1(StageEventState *state)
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
            if (!IsGameFlagSet(FLAG_DEFENSE_AREA_B_AREA1_CLEARED)) {
                SpawnStageEntities(g_defenseAreaBArea1Entities, 2);
                SetGameFlag(FLAG_DOOR_LOCKED(1));
            }
        case 1:
            if (IsGameFlagSet(FLAG_DEFENSE_AREA_B_AREA1_CLEARED)) {
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
                return;
            }
            first = state->entities[0].header;
            second = state->entities[1].header;
            if (!(first->flags & ENTITY_ACTIVE) && !(second->flags & ENTITY_ACTIVE)) {
                SetGameFlag(FLAG_DEFENSE_AREA_B_AREA1_CLEARED);
            }
            break;
    }
}

/* 0x800E7154 */
void SetupDefenseAreaB(void)
{
    g_actorTypes = g_defenseAreaBActorTypes;
    g_modelTypes = g_defenseAreaBModelTypes;
    g_objectTypes = g_defenseAreaBObjectTypes;
    g_unitTypes = g_defenseAreaBUnitTypes;
    g_smallTypes = g_defenseAreaBSmallTypes;
    g_stageSpawnTriggers = g_defenseAreaBSpawnTriggers;
    g_stageSpawnGroups = g_defenseAreaBSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_defenseAreaBAreaSignals;
    g_stagePaletteFades = g_defenseAreaBPaletteFades;
    g_cellZones = 0;
    ResetSpawners(5);
    g_stageEventScenes = g_defenseAreaBEventScenes;
    g_stageVoiceClips = g_defenseAreaBVoiceClips;
    g_stageVoiceClipsHigh = g_defenseAreaBVoiceClipsHigh;
    SetupStageAudio(MUSIC_DEFENSE_AREA, 1);
    g_stageMapDrawer = DrawMapDefenseArea;
    g_minimapDrawer = DrawMinimapDefenseArea;
}

/* 0x800E741C */
void UpdateDefenseAreaB(void)
{
    if (IsGameFlagSet(FLAG_HIGH_GRAVITY)) {
        g_player.drag = 12;
    } else if (IsGameFlagSet(FLAG_LOW_GRAVITY)) {
        g_player.drag = -8;
    } else {
        g_player.drag = 0;
    }
    g_defenseAreaBAreaScripts[g_currentArea](&g_stageEventState);
}

/* 0x800E726C */
void EnterDefenseAreaB_Area(int mode)
{
    LoadMapRenderHeader(&g_defenseAreaBMapTileTextures, g_defenseAreaBAreaFogLevels,
                        &g_defenseAreaBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_defenseAreaBBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_defenseAreaBBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_defenseAreaBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_defenseAreaBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareDefenseAreaB_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_defenseAreaBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800E74A0 */
void UpdateDefenseAreaB_Area0(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E75B4 */
void UpdateDefenseAreaB_Area2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E75E4 */
void UpdateDefenseAreaB_Area3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7704 */
void UpdateDefenseAreaB_Area5(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E78CC */
void UpdateDefenseAreaB_Area9(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E79B8 */
void UpdateDefenseAreaB_Area11(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E79E8 */
void UpdateDefenseAreaB_Area12(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7A18 */
void UpdateDefenseAreaB_Area13(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7B48 */
void UpdateDefenseAreaB_Area15(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}
