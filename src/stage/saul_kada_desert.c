#include "angles.h"
#include "area_transition.h"
#include "audio_state.h"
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
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "kimotoma_stage_loading.h"
#include "main_resource_slots.h"
#include "map_piece.h"
#include "message_ids.h"
#include "player.h"
#include "player_views.h"
#include "saul_kada_desert_loading.h"
#include "saul_kada_desert_tables.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800E76D8 */
void UpdateSaulKadaDesert_Oasis(StageEventState *state)
{
    switch (state->step) {
        case 0:
            SetSpawnerKindsEnabled(2, 0);
            if (!IsGameFlagSet(FLAG_SAUL_KADA_DESERT_SCENE_58_SEEN)) {
                SpawnStageEntities(g_saulKadaDesertOasisActors, 1);
                SetGameFlag(FLAG_SAUL_KADA_DESERT_SCENE_58_SEEN);
                StartEventScene(EVENT_SCENE_SAUL_KADA_58);
                return;
            }
            SpawnStageEntities(g_saulKadaDesertOasisActors, 2);
            state->step++;
            break;
        case 1:
            SpawnStageEntities(g_saulKadaDesertOasisMessageTrigger, 1);
            state->step++;
            return;
        case 2:
            break;
    }
}

/* 0x800E7784 */
void UpdateSaulKadaDesertArea1_Story12(StageEventState *state)
{
    if (state->step == 0) {
        SetSpawnerKindsEnabled(2, 1);
        SpawnStageEntities(g_saulKadaDesertArea1Story12MessageTriggers, 7);
        state->step++;
    }
}

/* 0x800E7270 */
void SetupSaulKadaDesert(void)
{
    g_actorTypes = g_saulKadaDesertActorTypes;
    g_modelTypes = g_saulKadaDesertModelTypes;
    g_objectTypes = g_saulKadaDesertObjectTypes;
    g_unitTypes = g_saulKadaDesertUnitTypes;
    g_smallTypes = g_saulKadaDesertSmallTypes;
    g_stageSpawnTriggers = g_saulKadaDesertSpawnTriggers;
    g_stageSpawnGroups = g_saulKadaDesertSpawnGroups;
    g_stageEncounters = &g_saulKadaDesertEncounters;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = g_saulKadaDesertCellZones;
    if (g_storyProgress <= 12)
        ResetSpawners(2);
    else
        ResetSpawners(0);
    g_stageEventScenes = g_saulKadaDesertEventScenes;
    g_stageVoiceClips = g_saulKadaDesertVoiceClips;
    g_stageVoiceClipsHigh = g_saulKadaDesertVoiceClipsHigh;
    SetupStageAudio(MUSIC_SAUL_KADA_DESERT, AUDIO_HAS_BATTLE_MUSIC | MUSIC_SAUL_KADA_DESERT_BATTLE << 8);
    g_minimapDrawer = DrawMinimapSaulKadaIsland;
    g_stageMapDrawer = DrawMapSaulKadaIsland;
}

/* 0x800E73A0 */
void EnterSaulKadaDesertArea(int mode)
{
    LoadMapRenderHeader(&g_saulKadaDesertMapTileTextures, g_saulKadaDesertFogLevels,
                        &g_saulKadaDesertAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_saulKadaDesertBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_saulKadaDesertBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_saulKadaDesertAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_saulKadaDesertAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareSaulKadaDesertArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    RestartSpawners();
    g_areaZones = 0;
    g_areaDoors = g_saulKadaDesertAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(g_gameplayState.location.bytes.area != 0);
}

/* 0x800E74DC */
void PrepareSaulKadaDesertArea(void)
{
    GameplayState *gameplay;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    if (g_storyProgress < 13) {
        SetAreaAutoNav(6, g_saulKadaDesertAutoNavAreas, &g_saulKadaDesertAutoNavExits);
    } else {
        SetAreaAutoNav(6, g_saulKadaDesertStory13AutoNavAreas, &g_saulKadaDesertStory13AutoNavExits);
    }
    gameplay = &g_gameplayState;
    if (gameplay->location.bytes.area == 0) {
        if (gameplay->storyProgress == 12) {
            if (IsGameFlagSet(FLAG_SAUL_KADA_DESERT_SCENE_58_SEEN)) {
                SetMapPieceState(g_mapCells[g_mapCellCountX * (60 - g_mapCellMinZ) + (69 - g_mapCellMinX)].attribute,
                                 0);
            } else {
                SetMapPieceState(g_mapCells[g_mapCellCountX * (60 - g_mapCellMinZ) + (69 - g_mapCellMinX)].attribute,
                                 1);
            }
        } else {
            SetMapPieceState(g_mapCells[g_mapCellCountX * (60 - g_mapCellMinZ) + (69 - g_mapCellMinX)].attribute, 1);
        }
    }
    g_ticksPerFrame = 2;
    g_playerUnderwater = 0;
    if (!IsGameFlagSet(ITEM_FLAG_BASE + ITEM_CLASS_SS_LICENSE)) {
        if (!IsGameFlagSet(ITEM_FLAG_BASE + ITEM_CLASS_S_LICENSE)) {
            if (!IsGameFlagSet(ITEM_FLAG_BASE + ITEM_CLASS_C_LICENSE)) {
                SetGameFlag(FLAG_DOOR_LOCKED(1));
            }
        }
    }
}

/* clang-format off */
/* 0x800F8E58 */
EntitySpawn g_saulKadaDesertArea1Story12MessageTriggers[7] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 14, 0, { MESSAGE_SAUL_KADA_DESERT_LANDMARKS, 0, 12, 0 },   450, 0,     0, 0x5C8 },
    { ENTITY_ACTIVE, 1, SPAWN_SMALL, 0x02, 0x1B, 0, 14, 0, { MESSAGE_SAUL_KADA_DESERT_IGNORE_ROBOTS, 0, 12, 0 },   900, 0,     0, 0x5C9 },
    { ENTITY_ACTIVE, 2, SPAWN_SMALL, 0x02, 0x1B, 0, 14, 0, { MESSAGE_SAUL_KADA_DESERT_GO_NORTH, 0, 12, 0 },  1800, 0,     0, 0x5CA },
    { ENTITY_ACTIVE, 3, SPAWN_SMALL, 0x02, 0x1B, 0, 15, 0, { MESSAGE_SAUL_KADA_DESERT_SINKHOLE, 0, 12, 6 },  2304, 0,  1536, 0x5CB },
    { ENTITY_ACTIVE, 4, SPAWN_SMALL, 0x02, 0x1B, 0, 15, 0, { MESSAGE_SAUL_KADA_DESERT_SINKHOLE, 0, 12, 5 },  1024, 0,  1536, 0x5CB },
    { ENTITY_ACTIVE, 5, SPAWN_SMALL, 0x02, 0x1B, 0, 15, 0, { MESSAGE_SAUL_KADA_DESERT_SINKHOLE, 0, 12, 6 },   512, 0, -2048, 0x5CB },
    { ENTITY_ACTIVE, 6, SPAWN_SMALL, 0x02, 0x1B, 0, 15, 0, { MESSAGE_SAUL_KADA_DESERT_SINKHOLE, 0, 12, 6 }, -9216, 0,  2560, 0x5CB },
};
/* clang-format on */

/* clang-format off */
/* 0x800F8E44 */
EntitySpawn g_saulKadaDesertOasisMessageTrigger[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_SMALL, 0x02, 0x1B, 0, 0, 0, { MESSAGE_SAUL_KADA_DESERT_CITY_TAKEN, 0, 12, 0 }, 0, 0, 0, 0x5D4 },
};
/* clang-format on */
