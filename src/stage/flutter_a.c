#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "carryable_actor_data.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_area_doors.h"
#include "flutter_map.h"
#include "flutter_stages.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_ids.h"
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
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* clang-format off */
/* 0x800EFFB8 */
EntitySpawn g_flutterABridgeRollAndNpc[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x60, 0, 1, 0, { 0, 0, 0, MESSAGE_FLUTTER_A_ROLL_TALK },   176, -1,  32, 2048 }, /* Roll */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_FLUTTER_A_DATA_TALK }, -144, -1, -96, 2048 }, /* Townsperson */
};
/* clang-format on */

/* 0x800E7828 */
void SpawnFlutterBridgeEntities(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_FLUTTER_REPAIRS_PAID) != 0 && IsGameFlagSet(FLAG_FLUTTER_REPAIR_TIMER_STARTED) == 0) {
        SetGameFlag(FLAG_FLUTTER_REPAIR_TIMER_STARTED);
        g_regionChangeCounters = 1;
    }
    if (state->subPhase == 0) {
        if (g_gameplayState.storyProgress == 2) {
            if (IsGameFlagSet(FLAG_SULPHUR_BOTTOM_SCENE_64_SEEN) != 0) {
                SpawnStageEntities(g_flutterABridgeRollAndNpc, 2);
            } else {
                SpawnStageEntities(g_flutterABridgeNpc, 1);
            }
        } else if (g_gameplayState.storyProgress > 2) {
            if (IsGameFlagSet(FLAG_FLUTTER_FIRE_DAMAGE_UNREPAIRED) == 0) {
                if (g_gameplayState.upgradeCostLevel == 0) {
                    if (IsGameFlagSet(FLAG_FLUTTER_BATHROOM_SCENE_SEEN) == 0) {
                        SetGameFlag(FLAG_ROLL_IN_BATHROOM);
                    }
                } else {
                    if (IsGameFlagSet(FLAG_ROLL_IN_BATHROOM) != 0) {
                        ClearGameFlag(FLAG_ROLL_IN_BATHROOM);
                    }
                    if (g_gameplayState.upgradeCostLevel == 2) {
                        if (IsGameFlagSet(FLAG_ROLL_BEHAVIOR_TALK_DONE) == 0) {
                            SetGameFlag(FLAG_ROLL_STAYS_IN_HER_ROOM);
                        } else if (IsGameFlagSet(FLAG_ROLL_STAYS_IN_HER_ROOM) != 0) {
                            ClearGameFlag(FLAG_ROLL_STAYS_IN_HER_ROOM);
                        }
                    } else if (IsGameFlagSet(FLAG_ROLL_STAYS_IN_HER_ROOM) != 0) {
                        ClearGameFlag(FLAG_ROLL_STAYS_IN_HER_ROOM);
                    }
                }
            }
            if (IsGameFlagSet(FLAG_ROLL_IN_BATHROOM) != 0 || IsGameFlagSet(FLAG_ROLL_STAYS_IN_HER_ROOM) != 0) {
                SpawnStageEntities(g_flutterABridgeNpc, 1);
            } else {
                SpawnStageEntities(g_flutterABridgeRollAndNpc, 2);
            }
        } else {
            SpawnStageEntities(g_flutterABridgeRollAndNpc, 2);
        }
        state->subPhase++;
    }
    if (IsGameFlagSet(FLAG_WEAPON_DEVELOPMENT_REQUESTED) != 0) {
        ClearGameFlag(FLAG_WEAPON_DEVELOPMENT_REQUESTED);
        SetupEventScene(EVENT_SCENE_WEAPON_DEVELOPMENT);
    }
}

/* 0x800E774C */
void PrepareFlutterArea(void)
{
    signed char i;
    SetAreaAutoNav(0xFF, 0, 0);
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    i = 0;
    do {
        ClearGameFlag(i + FLAG_ALL_DOORS_LOCKED);
    } while (++i < 32);
}

/* 0x800E75F8 */
void ChooseFlutterAAreaByRegion(void)
{
    int arrival, stage, area;
    switch (g_currentRegion) {
        case 0:
            arrival = 0;
            stage = 8;
            area = 0;
            break;
        case 1:
            arrival = g_storyProgress < 2u ? 1 : 7;
            stage = 0x10;
            area = 0;
            break;
        case 2:
            arrival = 2;
            stage = 0x3f;
            area = 0;
            break;
        case 3:
            arrival = 3;
            stage = 0x24;
            area = 0;
            break;
        case 4:
            arrival = 4;
            stage = 0x17;
            area = 0;
            break;
        case 5:
            if (g_storyProgress < 17u) {
                arrival = 5;
                stage = 0x23;
                area = 0;
            } else {
                arrival = 8;
                stage = 0x1f;
                area = 0;
            }
            break;
        case 6:
            if (g_storyProgress < 13u) {
                arrival = 6;
                stage = 0x48;
                area = 0;
            } else {
                arrival = 9;
                stage = 0x3c;
                area = 3;
            }
            break;
        default:
            arrival = stage = area = 0;
            break;
    }
    g_flutterAExitArrival = g_flutterAExitArrivals[arrival];
    g_flutterAExitStage = stage;
    g_flutterAExitArea = area;
}

/* 0x800E73C4 */
void SetupFlutterA(void)
{
    g_actorTypes = g_flutterAActorTypes;
    g_modelTypes = g_flutterAModelTypes;
    g_objectTypes = g_flutterAObjectTypes;
    g_unitTypes = g_flutterAUnitTypes;
    g_smallTypes = g_flutterASmallTypes;
    g_stageSpawnTriggers = g_flutterASpawnTriggers;
    g_stageSpawnGroups = g_flutterASpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_flutterAEventScenes;
    g_stageEventScene30 = RunFlutterAState;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_FLUTTER, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapFlutter;
}

/* 0x800E74C4 */
void EnterFlutterA_Area(int mode)
{
    LoadMapRenderHeader(&g_flutterAMapTileTextures, g_flutterAFogLevels,
                        &g_flutterAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_flutterABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_flutterABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_flutterAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_flutterAAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareFlutterArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    ChooseFlutterAAreaByRegion();
    g_areaDoors = g_flutterAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}

/* 0x800E77B0 */
void UpdateFlutterA(void)
{
    g_flutterAAreaScripts[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
    UpdateFlutterA_StoryFlags();
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E79E8 */
void UpdateFlutterA_StoryFlags(void)
{
    int flagSet;
    flagSet = IsGameFlagSet(FLAG_ROLL_TALK_CHOICE_SHOWN);
    if (flagSet == 0) {
        flagSet = IsGameFlagSet(FLAG_ROLL_WISH_CHOICE_SHOWN);
        if (flagSet != 0) {
            flagSet = IsGameFlagSet(FLAG_FLUTTER_HAS_REFRIGERATOR);
            if (flagSet == 0) {
                SetGameFlag(FLAG_ROLL_TALK_CHOICE_SHOWN);
                return;
            }
            flagSet = IsGameFlagSet(FLAG_FLUTTER_GETS_NEWSPAPER);
            if (flagSet == 0) {
                SetGameFlag(FLAG_ROLL_TALK_CHOICE_SHOWN);
                return;
            }
            flagSet = IsGameFlagSet(FLAG_FLUTTER_HAS_NEW_TV);
            if (flagSet == 0) {
                SetGameFlag(FLAG_ROLL_TALK_CHOICE_SHOWN);
                return;
            }
        }
        flagSet = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_STUFFED_DOLL);
        if (flagSet != 0) {
            SetGameFlag(FLAG_ROLL_TALK_CHOICE_SHOWN);
            return;
        }
        flagSet = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_CUSHION);
        if (flagSet != 0) {
            SetGameFlag(FLAG_ROLL_TALK_CHOICE_SHOWN);
            return;
        }
        flagSet = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_MODEL_SHIP);
        if (flagSet != 0) {
            SetGameFlag(FLAG_ROLL_TALK_CHOICE_SHOWN);
            return;
        }
    } else {
        flagSet = IsGameFlagSet(FLAG_FLUTTER_HAS_REFRIGERATOR);
        if (flagSet != 0) {
            flagSet = IsGameFlagSet(FLAG_FLUTTER_GETS_NEWSPAPER);
            if (flagSet != 0) {
                flagSet = IsGameFlagSet(FLAG_FLUTTER_HAS_NEW_TV);
                if (flagSet != 0) {
                    ClearGameFlag(FLAG_ROLL_WISH_CHOICE_SHOWN);
                }
            }
        }
        flagSet = IsGameFlagSet(FLAG_ROLL_WISH_CHOICE_SHOWN);
        if (flagSet == 0) {
            flagSet = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_STUFFED_DOLL);
            if (flagSet == 0) {
                flagSet = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_CUSHION);
                if (flagSet == 0) {
                    flagSet = IsGameFlagSet(ITEM_FLAG_BASE + ITEM_MODEL_SHIP);
                    if (flagSet == 0) {
                        ClearGameFlag(FLAG_ROLL_TALK_CHOICE_SHOWN);
                    }
                }
            }
        }
    }
}

/* 0x800E7B10 */
void UpdateFlutterA_Bridge_Story0(StageEventState *state)
{
    int flagSet;
    flagSet = IsGameFlagSet(FLAG_FLUTTER_BRIDGE_SCENE_4C_SEEN);
    if (flagSet == 0) {
        SetGameFlag(FLAG_FLUTTER_BRIDGE_SCENE_4C_SEEN);
        SetGameFlag(FLAG_ROLL_TALK_CHOICE_SHOWN);
        SetGameFlag(FLAG_FLUTTER_FIRE_DAMAGE_UNREPAIRED);
        SetGameFlag(FLAG_ROLL_WISH_CHOICE_SHOWN);
        StartEventScene(EVENT_SCENE_FLUTTER_4C);
        return;
    }
    SpawnFlutterBridgeEntities(state);
}

/* 0x800E7B88 */
void UpdateFlutterA_Bridge_Story1(StageEventState *state)
{
    SpawnFlutterBridgeEntities(state);
}

/* 0x800E7BF0 */
void UpdateFlutterA_Bridge_Story2To20(StageEventState *state)
{
    SpawnFlutterBridgeEntities(state);
}

/* 0x800E7BA8 */
void UpdateFlutterA_Deck_Story1(StageEventState *state)
{
    if (g_gameplayState.region == 1) {
        SetGameFlag(FLAG_DOOR_LOCKED(1));
        return;
    }
    ClearGameFlag(FLAG_DOOR_LOCKED(1));
}

/* 0x800E7C10 */
void UpdateFlutterA_Deck_Story2To20(void)
{
    int flagSet;
    if (g_upgradeCostLevel != 0) {
        flagSet = IsGameFlagSet(FLAG_ROLL_IN_BATHROOM);
        if (flagSet != 0) {
            ClearGameFlag(FLAG_ROLL_IN_BATHROOM);
        }
    }
    if (g_upgradeCostLevel == 2) {
        flagSet = IsGameFlagSet(FLAG_ROLL_BEHAVIOR_TALK_DONE);
        if (flagSet == 0) {
            SetGameFlag(FLAG_ROLL_STAYS_IN_HER_ROOM);
            return;
        }
        flagSet = IsGameFlagSet(FLAG_ROLL_STAYS_IN_HER_ROOM);
        if (flagSet != 0) {
            ClearGameFlag(FLAG_ROLL_STAYS_IN_HER_ROOM);
            return;
        }
    } else {
        flagSet = IsGameFlagSet(FLAG_ROLL_STAYS_IN_HER_ROOM);
        if (flagSet != 0) {
            ClearGameFlag(FLAG_ROLL_STAYS_IN_HER_ROOM);
        }
    }
}

/* 0x800E7B78 */
void FlutterA_DoNothing(void *unused)
{
}

/* 0x800E7B80 */
void FlutterA_DoNothing2(void *unused)
{
}

/* 0x800E7C98 */
void FlutterA_DoNothing3(void *unused)
{
}
