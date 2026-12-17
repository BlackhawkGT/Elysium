#include "gameplay_state.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "entity_descriptor_creation.h"
#include "pokte_plains.h"
#include "scene_event_runners.h"
#include "stage_loading.h"
#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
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
#include "map_piece.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "sound_names.h"
#include "main_resource_updates.h"
#include "manda_island_map.h"
#include "message_ids.h"
#include "trigger_spawner.h"


/* 0x800E77C4 */
void UpdatePoktePlains_PokteVillage(StageEventState *state)
{
    if (state->step == 0) {
        if (IsGameFlagSet(0x580)) {
            if (!IsGameFlagSet(FLAG_POKTE_PLAINS_SCENE_14_SEEN)) {
                SetGameFlag(FLAG_POKTE_PLAINS_SCENE_14_SEEN);
                StartEventScene(EVENT_SCENE_MANDA_14);
            }
        }
        state->step++;
    }
}

/* 0x800E7834 */
void UpdatePoktePlains_DomedRuins_Story4(StageEventState *state)
{
    switch (state->step) {
        case 0:
            SpawnStageEntities(g_poktePlainsStageAreaSpawn, 1);
            if (IsGameFlagSet(FLAG_POKTE_PLAINS_SCENE_14_SEEN))
                state->step = 2;
            else
                state->step = 1;
            return;
        case 2:
            break;
        case 1:
            if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
                if ((signed char)g_areaTransition.doorId == 1) {
                    SetGameFlag(0x580);
                    FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
                }
                state->step++;
                return;
            }
            break;
    }
}

/* 0x800E7518 */
void PreparePoktePlainsArea(void)
{
    unsigned cellIndex;
    int i;
    SetAreaAutoNav(3, g_poktePlainsAutoNavAreas, g_poktePlainsAutoNavExits);
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    if (g_gameplayState.location.bytes.area == 0 && g_gameplayState.storyProgress == 3) {
        if (IsGameFlagSet(FLAG_POKTE_PLAINS_SCENE_56_SEEN) == 0) {
            cellIndex = g_mapCellCountX * (74 - g_mapCellMinZ) + 76;
            cellIndex -= g_mapCellMinX;
            SetMapPieceState(g_mapCells[cellIndex].attribute, 1);
        }
    }
    for (i = 0; i < 32; i++)
        ClearGameFlag(FLAG_DOOR_LOCKED(i));
}

/* 0x800E7220 */
void SetupPoktePlains(void)
{
    g_actorTypes = g_poktePlainsActorTypes;
    g_modelTypes = g_poktePlainsModelTypes;
    g_objectTypes = g_poktePlainsObjectTypes;
    g_unitTypes = g_poktePlainsUnitTypes;
    g_smallTypes = g_poktePlainsSmallTypes;
    g_stageSpawnTriggers = g_poktePlainsSpawnTriggers;
    g_stageSpawnGroups = g_poktePlainsSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageWalkRoutes = g_poktePlainsWalkRoutes;
    g_stageEventScenes = g_poktePlainsEventScenes;
    g_stageEventScene08 = 0;
    g_stageVoiceClips = g_poktePlainsVoiceClips;
    g_stageVoiceClipsHigh = g_poktePlainsVoiceClipsHigh;
    SetupStageAudio(MUSIC_POKTE_PLAINS, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapMandaIsland;
}

/* 0x800E7338 */
void EnterPoktePlainsArea(int mode)
{
    LoadMapRenderHeader(&g_poktePlainsMapTileTextures, g_poktePlainsAreaFogLevels[g_gameplayState.location.bytes.area],
                        &g_poktePlainsAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_poktePlainsBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_poktePlainsBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_poktePlainsAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_poktePlainsAreaCameras[g_gameplayState.location.bytes.area]);
    PreparePoktePlainsArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    if (g_gameplayState.storyProgress == 3)
        g_poktePlainsVillageDoorArea = 5;
    else
        g_poktePlainsVillageDoorArea = 0;
    ClearGameFlag(FLAG_POKTE_CAVERNS_MIRUMIJEE_AMBUSH_DONE);
    if (g_storyProgress == 4 && !IsGameFlagSet(FLAG_POKTE_PLAINS_SCENE_14_SEEN)) {
        g_poktePlainsRuinsDoorStage = 0x24;
        g_poktePlainsRuinsDoorArea = 1;
    } else {
        g_poktePlainsRuinsDoorStage = 0x12;
        g_poktePlainsRuinsDoorArea = 0;
    }
    g_areaDoors = g_poktePlainsAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
    g_minimapDrawer = g_gameplayState.location.bytes.area != 2 ? DrawMinimapMandaIsland : 0;
}

/* clang-format off */
/* 0x800F21D0 */
EntitySpawn g_poktePlainsStageAreaSpawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU }, 336, -1, -32, 2048 },
};
/* clang-format on */

/* 0x800E76E4 */
void UpdatePoktePlainsArea0_Story4To20(StageEventState *state)
{
    int reputation;
    uint32_t count;
    reputation = g_gameplayState.reputation;
    if (state->step != 0) {
        return;
    }
    SpawnStageEntities(g_poktePlainsArea0Entities, 2);
    if (g_gameplayState.storyProgress <= 11) {
        SpawnStageEntities(&g_poktePlainsServbot, 1);
    }
    if (reputation >= 16384) {
        count = 6;
    } else if (reputation >= 12288) {
        count = 4;
    } else if (reputation >= 8192) {
        count = 3;
    } else if (reputation >= 4096) {
        count = 2;
    } else if (reputation >= 0) {
        count = 1;
    } else {
        count = 0;
    }
    if (count != 0) {
        SpawnStageEntities(&g_poktePlainsVillagers, count);
    }
    ++state->step;
}
