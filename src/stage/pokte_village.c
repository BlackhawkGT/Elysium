#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "entity_descriptor_creation.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "pokte_village.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_runners.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "entity_spawn.h"
#include "race_state.h"
#include "gameplay_runtime_state.h"
#include "entity.h"
#include "stage_data.h"
#include "stage_controller_tables.h"
#include "stage_functions.h"
#include "map_piece.h"
#include "map_piece_functions.h"
#include "sound_names.h"
#include "manda_island_map.h"
#include "shop_scene_steps.h"
#include "trigger_spawner.h"


/* 0x800E7600 */
void UpdatePokteVillageArea5(StageEventState *state)
{
    if (state->step == 0) {
        if (!IsGameFlagSet(FLAG_POKTE_VILLAGE_SCENE_1B_SEEN)) {
            StartEventScene(EVENT_SCENE_MANDA_1B);
            SetGameFlag(FLAG_POKTE_VILLAGE_SCENE_1B_SEEN);
        }
        ++state->step;
    }
}

/* 0x800E729C */
void SetupPokteVillage(void)
{
    g_actorTypes = g_pokteVillageActorTypes;
    g_modelTypes = g_pokteVillageModelTypes;
    g_objectTypes = g_pokteVillageObjectTypes;
    g_unitTypes = g_pokteVillageUnitTypes;
    g_smallTypes = g_pokteVillageSmallTypes;
    g_stageSpawnTriggers = g_pokteVillageSpawnTriggers;
    g_stageSpawnGroups = g_pokteVillageSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageWalkRoutes = g_pokteVillageWalkRoutes;
    g_stageEventScenes = g_pokteVillageEventScenes;
    g_stageEventScene08 = RunShopScene;
    g_stageVoiceClips = g_pokteVillageVoiceClips;
    g_stageVoiceClipsHigh = g_pokteVillageVoiceClipsHigh;
    if (g_gameplayState.storyProgress <= 3u)
        SetupStageAudio(MUSIC_NONE, 0);
    else
        SetupStageAudio(MUSIC_POKTE_VILLAGE, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapMandaIsland;
}

/* 0x800E73D0 */
void EnterPokteVillageArea(int mode)
{
    LoadMapRenderHeader(&g_pokteVillageMapTileTextures,
                        g_pokteVillageAreaFogLevels[g_gameplayState.location.bytes.area],
                        &g_pokteVillageAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_pokteVillageBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_pokteVillageBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_pokteVillageAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_pokteVillageAreaCameras[g_gameplayState.location.bytes.area]);
    PreparePokteVillageArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_pokteVillageAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(g_gameplayState.location.bytes.area == 6);
    g_minimapDrawer = g_gameplayState.location.bytes.area != 0 ? 0 : DrawMinimapMandaIsland;
}

/* 0x800E753C */
void PreparePokteVillageArea(void)
{
    SetAreaAutoNav(3, g_pokteVillageAutoNavAreas, g_pokteVillageAutoNavExits);
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
}

/* These areas pass SpawnStageEntity a second argument that its prototype doesn't have. */

extern EntitySpawn g_pokteVillageArea1Story4To7Spawn;

/* 0x800E7E2C */
void UpdatePokteVillageArea1_Story4To7(StageEventState *state)
{
    int spawn = 1;

    if (state->step == 0) {
        if (g_storyProgress == 4) {
            spawn = IsGameFlagSet(FLAG_POKTE_PLAINS_SCENE_14_SEEN) != 0;
        }
        if (spawn) {
            ((SpawnStageEntityWithExtra)SpawnStageEntity)(&g_pokteVillageArea1Story4To7Spawn, 0);
        }
        ++state->step;
    }
}

extern EntitySpawn g_pokteVillageArea2Story4To7Spawn;

/* 0x800E7EA0 */
void UpdatePokteVillageArea2_Story4To7(StageEventState *state)
{
    int spawn = 1;

    if (state->step == 0) {
        if (g_storyProgress == 4) {
            spawn = IsGameFlagSet(FLAG_POKTE_PLAINS_SCENE_14_SEEN) != 0;
        }
        if (spawn) {
            ((SpawnStageEntityWithExtra)SpawnStageEntity)(&g_pokteVillageArea2Story4To7Spawn, 0);
        }
        ++state->step;
    }
}

extern EntitySpawn g_pokteVillageArea3Story4To7Spawn;

/* 0x800E7F14 */
void UpdatePokteVillageArea3_Story4To7(StageEventState *state)
{
    int spawn = 1;

    if (state->step == 0) {
        if (g_storyProgress == 4) {
            spawn = IsGameFlagSet(FLAG_POKTE_PLAINS_SCENE_14_SEEN) != 0;
        }
        if (spawn) {
            ((SpawnStageEntityWithExtra)SpawnStageEntity)(&g_pokteVillageArea3Story4To7Spawn, 0);
        }
        ++state->step;
    }
}

extern EntitySpawn g_pokteVillageArea4Story4To7Spawn;

/* 0x800E7F88 */
void UpdatePokteVillageArea4_Story4To7(StageEventState *state)
{
    int spawn = 1;

    if (state->step == 0) {
        if (g_storyProgress == 4) {
            spawn = IsGameFlagSet(FLAG_POKTE_PLAINS_SCENE_14_SEEN) != 0;
        }
        if (spawn) {
            ((SpawnStageEntityWithExtra)SpawnStageEntity)(&g_pokteVillageArea4Story4To7Spawn, 0);
        }
        ++state->step;
    }
}

/* 0x800E7928 */
void UpdatePokteVillageArea0(StageEventState *state)
{
    int i;
    FlaggedCell *spot;
    int spawn = 1;
    switch (state->step) {
        case 0:
            g_pokteRepairCost = 0;
            if (IsGameFlagSet(FLAG_POKTE_VILLAGE_UNHARMED) == 0 && IsGameFlagSet(FLAG_POKTE_VILLAGE_REBUILT) == 0) {
                while (g_saveGameplayState.pokteRepairPaid >= 1000) {
                    g_saveGameplayState.pokteRepairPaid -= 1000;
                    for (i = 0; i < 4; i++) {
                        if (IsGameFlagSet(g_pokteDamageFlags[i].a)) {
                            if (IsGameFlagSet(g_pokteDamageFlags[i].b)) {
                                ClearGameFlag(g_pokteDamageFlags[i].b);
                            } else {
                                ClearGameFlag(g_pokteDamageFlags[i].a);
                                SetGameFlag(g_pokteDamageFlags[i].b);
                                switch (i) {
                                    case 1:
                                        for (i = 0; i < 2; i++) {
                                            SetGameFlag(g_pokteSpot1RepairedFlags[i]);
                                        }
                                        break;
                                    case 0:
                                        for (i = 0; i < 3; i++) {
                                            SetGameFlag(g_pokteSpot0RepairedFlags[i]);
                                        }
                                        break;
                                }
                            }
                            break;
                        }
                    }
                    for (i = 0; i < 4; i++) {
                        if (IsGameFlagSet(g_pokteDamageFlags[i].a)) {
                            break;
                        }
                    }
                    if (i == 4) {
                        SetGameFlag(FLAG_POKTE_VILLAGE_REBUILT);
                        AdjustReputation(5000);
                        break;
                    }
                }
                if (IsGameFlagSet(FLAG_POKTE_VILLAGE_REBUILT) == 0) {
                    for (i = 0; i < 4; i++) {
                        if (IsGameFlagSet(g_pokteDamageFlags[i].a)) {
                            if (IsGameFlagSet(g_pokteDamageFlags[i].b)) {
                                g_pokteRepairCost += 2000;
                            } else {
                                g_pokteRepairCost += 1000;
                            }
                        }
                    }
                }
            }
            for (i = 0; i < 4; i++) {
                spot = &g_pokteDamagedSpots[i];
                if (IsGameFlagSet(spot->id)) {
                    spot = &g_pokteWreckedSpots[i];
                    if (IsGameFlagSet(spot->id)) {
                        SetMapPieceState(
                            (short)g_mapCells[g_mapCellCountX * (spot->y - g_mapCellMinZ) + (spot->x - g_mapCellMinX)]
                                .attribute,
                            2);
                    } else {
                        spot = &g_pokteDamagedSpots[i];
                        SetMapPieceState(
                            (short)g_mapCells[g_mapCellCountX * (spot->y - g_mapCellMinZ) + (spot->x - g_mapCellMinX)]
                                .attribute,
                            1);
                    }
                } else {
                    SetMapPieceState(
                        (short)g_mapCells[g_mapCellCountX * (spot->y - g_mapCellMinZ) + (spot->x - g_mapCellMinX)]
                            .attribute,
                        0);
                }
            }
            SpawnStageEntities(g_pokteVillageExaminableObject, 1);
            if (g_storyProgress == 4 && IsGameFlagSet(FLAG_POKTE_PLAINS_SCENE_14_SEEN) == 0) {
                spawn = 0;
            }
            if (spawn) {
                SpawnStageEntities(g_pokteVillageVillagers, 4);
                if (IsGameFlagSet(g_pokteDamageFlags[1].b) && IsGameFlagSet(g_pokteDamageFlags[1].a)) {
                    SpawnStageEntities(&g_pokteVillageVillagers[4], 1);
                }
                if (IsGameFlagSet(g_pokteDamageFlags[0].b) && IsGameFlagSet(g_pokteDamageFlags[0].a)) {
                    SpawnStageEntities(g_pokteVillageSpot1Villager, 1);
                }
            }
            if (IsGameFlagSet(FLAG_POKTE_VILLAGE_UNHARMED) == 0 && IsGameFlagSet(FLAG_POKTE_VILLAGE_REBUILT) == 0) {
                state->step = 1;
            } else {
                state->step = 2;
            }
            break;

        case 1:
            if (g_saveGameplayState.pokteRepairPaid >= g_pokteRepairCost) {
                SetGameFlag(FLAG_POKTE_VILLAGE_REPAIRS_PAID);
                state->step++;
            }
            break;
        case 2:
            return;
    }
}

/* 0x800E7660 */
void UpdatePokteVillageArea6(StageEventState *state)
{
    int i;
    FlaggedCell *spot;

    for (i = 0; i < 4; i++) {
        spot = &g_pokteDamagedSpots[i];
        if (IsGameFlagSet(spot->id) == 0) {
            if (GetMapCellPieceFlags(
                    (int16_t)g_mapCells[g_mapCellCountX * (spot->y - g_mapCellMinZ) + (spot->x - g_mapCellMinX)]
                        .attribute) >= 1) {
                SetGameFlag(spot->id);
            }
        }
        if (i < 4) {
            if (IsGameFlagSet(spot->id) != 0) {
                spot = &g_pokteWreckedSpots[i];
                if (IsGameFlagSet(spot->id) == 0) {
                    if (GetMapCellPieceFlags(
                            (int16_t)g_mapCells[g_mapCellCountX * (spot->y - g_mapCellMinZ) + (spot->x - g_mapCellMinX)]
                                .attribute) >= 2) {
                        SetGameFlag(spot->id);
                    }
                }
            }
        }
    }
    switch (state->step) {
        case 0:
            ((SpawnStageEntityWithExtra)SpawnStageEntity)(&g_pokteVillageJagdKrabbe, 0);
            break;
        case 1:
            if (IsGameFlagSet(FLAG_JAGD_KRABBE_DEFEATED) == 0) {
                return;
            }
            StartEventScene(EVENT_SCENE_MANDA_1C);
            g_pokteRepairPaid = 0;
            if (IsGameFlagSet(g_pokteDamageFlags[1].a) == 0) {
                for (i = 0; i < 2; i++) {
                    SetGameFlag(g_pokteSpot1RepairedFlags[i]);
                }
            }
            if (IsGameFlagSet(g_pokteDamageFlags[0].a) == 0) {
                for (i = 0; i < 3; i++) {
                    SetGameFlag(g_pokteSpot0RepairedFlags[i]);
                }
            }
            for (i = 0; i < 4; i++) {
                spot = &g_pokteDamagedSpots[i];
                if (IsGameFlagSet(spot->id) != 0) {
                    break;
                }
            }
            if (i == 4) {
                SetGameFlag(FLAG_POKTE_VILLAGE_UNHARMED);
            }
            break;
        case 2:
        default:
            return;
    }
    state->step++;
}
