#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "entity_views.h"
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
#include "main_functions.h"
#include "main_resource_bits.h"
#include "main_resource_update_values.h"
#include "main_resource_updates.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "race_state.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_runners.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "shop_scene_steps.h"
#include "shop_tables.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800E7C54 */
void UpdateKimotomaA_CentralArea_Story13To20(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        SetGameFlag(FLAG_DOOR_LOCKED(1));
        SpawnStageEntities(g_kimotomaACentralTownspeople, 5);
        state->step++;
    }
}

/* 0x800E78E0 */
void UpdateKimotomaA_Area0_Story12(StageEventState *state)
{
    switch (state->step) {
        case 0:
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            ClearGameFlag(FLAG_DOOR_LOCKED(1));
            SetGameFlag(0x5C8);
            SetGameFlag(0x5C9);
            SetGameFlag(0x5CA);
            SpawnStageEntities(g_kimotomaAArea0Npc, 1);
            if (IsGameFlagSet(FLAG_KIMOTOMA_A_AREA0_BANNER_SHOWN) != 0) {
                state->step = 2;
                FadeAudioChannelsToLevel(4, 546, 0, 0);
                return;
            }
            SetGameFlag(FLAG_KIMOTOMA_A_AREA0_BANNER_SHOWN);
            state->step++;
        case 1:
            if (KimotomaA_PlayBannerDialogue(state) != 0) {
                state->step++;
            }
        case 2:
            break;
    }
}

/* 0x800E79C0 */
void UpdateKimotomaA_CentralArea_Story12(StageEventState *state)
{
    uint16_t *flagPair;
    unsigned int pairsLeft;
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        flagPair = g_kimotomaACentralAreaDefeatFlags;
        pairsLeft = 3;
        do {
            if (IsGameFlagSet(flagPair[1]) != 0) {
                SetStageFlag(flagPair[0]);
            }
            flagPair += 2;
        } while (pairsLeft-- > 0);
        SpawnCountingGroup(0);
        if (IsGameFlagSet(FLAG_KIMOTOMA_A_CENTRAL_ENEMIES_DEFEATED) == 0) {
            RestoreAudioChannelLevels(4, 546, 0);
        }
        state->step++;
    }
    if (IsGameFlagSet(FLAG_KIMOTOMA_A_CENTRAL_ENEMIES_DEFEATED) == 0) {
        if (GetCountingGroupAlive() == 0) {
            SetGameFlag(FLAG_KIMOTOMA_A_CENTRAL_ENEMIES_DEFEATED);
            FadeAudioChannelsToLevel(4, 273, 0, 0);
        }
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        flagPair = g_kimotomaACentralAreaDefeatFlags;
        pairsLeft = 3;
        do {
            if (IsStageFlagSet(flagPair[0]) != 0) {
                SetGameFlag(flagPair[1]);
            }
            flagPair += 2;
        } while (pairsLeft-- > 0);
    }
}

/* 0x800E7758 */
void PrepareKimotomaA_Area(void)
{
    unsigned int cellIndex;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    if (g_gameplayState.storyProgress < 13) {
        SetAreaAutoNav(6, g_kimotomaAEarlyAutoNavAreas, g_kimotomaAEarlyAutoNavExits);
    } else {
        SetAreaAutoNav(6, g_kimotomaALateAutoNavAreas, g_kimotomaALateAutoNavExits);
    }
    if (g_gameplayState.location.bytes.area == 1 && g_gameplayState.storyProgress > 12) {
        cellIndex = g_mapCellCountX * (73 - g_mapCellMinZ) + 64;
        cellIndex -= g_mapCellMinX;
        SetMapPieceState(g_mapCells[cellIndex].attribute, 1);
    }
}

/* 0x800E7BF4 */
void UpdateKimotomaA_Area0_Story13To20(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        ClearGameFlag(FLAG_DOOR_LOCKED(1));
        SpawnStageEntities(g_kimotomaAArea0Townspeople, 3);
        state->step++;
    }
}

/* 0x800E7480 */
void SetupKimotomaA(void)
{
    int mode;
    int flagSet;
    g_actorTypes = g_kimotomaAActorTypes;
    g_modelTypes = g_kimotomaAModelTypes;
    g_objectTypes = g_kimotomaAObjectTypes;
    g_unitTypes = g_kimotomaAUnitTypes;
    g_smallTypes = g_kimotomaASmallTypes;
    g_stageSpawnTriggers = g_kimotomaASpawnTriggers;
    g_stageSpawnGroups = g_kimotomaASpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(4);
    g_stageWalkRoutes = g_kimotomaAWalkRoutes;
    g_stageEventScenes = g_kimotomaAEventScenes;
    g_stageEventScene08 = RunShopScene;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = g_kimotomaAVoiceClipsHigh;
    if (g_gameplayState.storyProgress < 13u) {
        SetupStageAudio(MUSIC_NONE, 0);
        if (g_gameplayState.location.bytes.area == 0)
            flagSet = IsGameFlagSet(FLAG_KIMOTOMA_A_AREA0_BANNER_SHOWN);
        else
            flagSet = IsGameFlagSet(FLAG_KIMOTOMA_A_CENTRAL_ENEMIES_DEFEATED);
        mode = 32;
        if (flagSet == 0)
            mode = 1;
        SetStageAudioParameters(MUSIC_KIMOTOMA_CRISIS, 0xFE, 2, mode);
    } else
        SetupStageAudio(MUSIC_KIMOTOMA, 0);
    g_minimapDrawer = DrawMinimapOutdoor;
    g_stageMapDrawer = DrawMapSaulKadaIsland;
}

/* 0x800E7608 */
void EnterKimotomaA_Area(int mode)
{
    LoadMapRenderHeader(&g_kimotomaAMapTileTextures, g_kimotomaAFogLevels,
                        &g_kimotomaAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_kimotomaABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_kimotomaABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_kimotomaAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_kimotomaAAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareKimotomaA_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_kimotomaAAreaDoors[g_gameplayState.location.bytes.area];
    if (g_gameplayState.storyProgress < 13u)
        SelectSpecialWeaponMode(1);
    else
        SelectSpecialWeaponMode(0);
    ClearGameFlag(0x5E3);
}

/* 0x800E7838 */
void UpdateKimotomaA(void)
{
    g_kimotomaAAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (g_gameplayState.storyProgress > 12) {
        if (IsGameFlagSet(FLAG_SHOP_REQUESTED) != 0) {
            SetupEventScene(EVENT_SCENE_SHOP);
        }
    }
}

/* 0x800E7B04 */
int KimotomaA_PlayBannerDialogue(StageEventState *state)
{
    switch (state->subStep) {
        case 0:
            ShowMissionBanner(84, 48, 1);
            BeginDialogueAtPosition(0, 0, 8, 0, MESSAGE_KIMOTOMA_A_MISSION);
            state->subStep++;
            break;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_TOGGLE_UPDATE);
            state->subStep++;
            break;
        case 2:
            if (g_dialogueEvent.active == 0) {
                state->subStep++;
                HideMissionBanner();
                g_playerControlLock = 0;
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_ENABLE_UPDATE);
                return 1;
            }
            break;
        case 3:
            return 1;
    }
    return 0;
}

/* 0x800F71A4 */
/* Stage flag and game flag for each of the four enemies. */
uint16_t g_kimotomaACentralAreaDefeatFlags[8] = { 1, 0x5AC, 2, 0x5AD, 3, 0x5AE, 4, 0x5AF };

/* clang-format off */
/* 0x800F6D08 */
EntitySpawn g_kimotomaAArea0Npc[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 160, MESSAGE_DATA_MENU }, 206, 0, -712, 0 }, /* Townsperson (Kimotoma) */
};
/* clang-format on */

/* clang-format off */
/* 0x800F6D1C */
EntitySpawn g_kimotomaAArea0Townspeople[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 37, 0, { 3, 0, 0, MESSAGE_KIMOTOMA_A_THANKS_FOR_SAVING_CITY },  -1024, 0,    0, 2048 }, /* Townsperson (Kimotoma) */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0,  8, 0, { 0, 128, 0, MESSAGE_KIMOTOMA_A_PET_OUTSIDE_AGAIN },  512, 0, 2048,    0 }, /* Townsperson (Kimotoma) */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 57, 0, { 0, 128, 0, MESSAGE_KIMOTOMA_A_PET_LIKED_INSIDE }, -160, 0, -768,    0 }, /* Townsperson (Kimotoma) */
};
/* clang-format on */

/* clang-format off */
/* 0x800F6D58 */
EntitySpawn g_kimotomaACentralTownspeople[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 45, 0, { 0, 0, 0, MESSAGE_KIMOTOMA_A_TOWN_SAFE_AGAIN },   -1536, 0,  1152, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 38, 0, { 1, 0, 0, MESSAGE_KIMOTOMA_A_RUINS_ARE_HOT },   -1280, 0,  -512,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 36, 0, { 2, 0, 0, MESSAGE_KIMOTOMA_A_VEGETABLES_STOLEN },    1792, 0, -1024, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 72, 0, { 0, 128, 0, MESSAGE_KIMOTOMA_A_OPEN_FIRST_SHOP },  1536, 0,     0, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 71, 0, { 0, 128, 0, MESSAGE_KIMOTOMA_A_OPEN_SECOND_SHOP }, -1040, 0,   384,    0 },
};
/* clang-format on */
