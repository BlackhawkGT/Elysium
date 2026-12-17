#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "effect_sprite.h"
#include "effects_small.h"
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
#include "player.h"
#include "player_functions.h"
#include "pokte_caverns.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "world_units.h"
#include "pokte_caverns_map.h"

/* 0x800E733C */
void UpdatePokteCavernsB_Area1(StageEventState *state)
{
    switch (state->step) {
        case 0:
            if (!IsGameFlagSet(FLAG_POKTE_CAVERNS_GIWAN_DEFEATED)) {
                SpawnStageEntities(g_pokteCavernsBArea1Giwan, 1);
                SetGameFlag(FLAG_ALL_DOORS_LOCKED);
                state->step++;
            } else {
                state->step = 2;
            }
            break;
        case 1:
            if (state->entities[0].actor->life < 0) {
                ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
                SetGameFlag(FLAG_POKTE_CAVERNS_GIWAN_DEFEATED);
                state->step++;
            }
            break;
        case 2:
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E7068 */
void SetupPokteCavernsB(void)
{
    g_actorTypes = g_pokteCavernsBActorTypes;
    g_modelTypes = g_pokteCavernsBModelTypes;
    g_objectTypes = g_pokteCavernsBObjectTypes;
    g_unitTypes = g_pokteCavernsBUnitTypes;
    g_smallTypes = g_pokteCavernsBSmallTypes;
    g_stageSpawnTriggers = g_pokteCavernsBSpawnTriggers;
    g_stageSpawnGroups = g_pokteCavernsBSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_pokteCavernsBPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0x15);
    g_stageEventScenes = g_pokteCavernsBEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_POKTE_CAVERNS, 1);
    g_stageMapDrawer = DrawMapPokteCaverns_PokteCavernsB;
    g_minimapDrawer = DrawMinimapPokteCaverns_PokteCavernsB;
}

/* 0x800E73F8 */
void UpdatePokteCavernsB_Area2(StageEventState *state)
{
    if (state->step == 0) {
        if (!IsGameFlagSet(FLAG_POKTE_CAVERNS_TREASURE_TAKEN)) {
            SpawnStageEntities(g_pokteCavernsBArea2FloatingTreasure, 1);
            state->step++;
        }
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* clang-format off */
/* 0x800EED54 */
EntitySpawn g_pokteCavernsBArea1Giwan[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x07, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 2048 },
};
/* clang-format on */

extern StageAreaUpdate g_pokteCavernsBAreaUpdates[];

/* 0x800E72C8 */
void UpdatePokteCavernsB(void)
{
    g_pokteCavernsBAreaUpdates[g_currentArea](&g_stageEventState);
}

/* 0x800E7168 */
void EnterPokteCavernsB_Area(int mode)
{
    LoadMapRenderHeader(&g_pokteCavernsBMapTileTextures, g_pokteCavernsBFogLevels,
                        &g_pokteCavernsBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_pokteCavernsBBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_pokteCavernsBBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_pokteCavernsBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_pokteCavernsBAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_pokteCavernsBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}
