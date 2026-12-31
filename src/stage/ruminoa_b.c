#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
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
#include "main_disc.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "ruminoa_stages.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "shop_scene_steps.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "world_units.h"

/* clang-format off */
/* 0x800F0260 */
EntitySpawn g_ruminoaBArea3Pig[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0A, 0, 2, 0, { 0, 0, 0, 0 }, -256, -16, 128, 2560 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F0238 */
EntitySpawn g_ruminoaBMastersRoomPeople[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 29, 0, { 0, 128, 0, MESSAGE_RUMINOA_B_SORRY_VILLAGER_TALK }, 256, -32,    0, 1024 }, /* Townsperson (Nino Island) */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 30, 0, { 1, 128, 1, MESSAGE_RUMINOA_B_FIREFIGHTER_TALK },   0,  -1, -224, 1280 }, /* Townsperson (Nino Island) */
};
/* clang-format on */

/* 0x800E7714 */
void UpdateRuminoaB_MastersRoom_Story6To8(StageEventState *state)
{
    switch (state->step) {
        case 0:
            SpawnStageEntities(g_ruminoaBMastersRoomPeople, 2);
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            state->step++;
            /* fall through */
        case 1:
            if (!IsGameFlagSet(FLAG_NINO_BATTLE_STARTED)) {
                if (IsGameFlagSet(0x580)) {
                    if (IsGameFlagSet(0x581) && g_eventSceneFlags == 0 && g_dialogueEvent.active == 0) {
                        BeginDialogueAtPosition(0, 0, 0xb, 0, MESSAGE_RUMINOA_B_WARP_TO_DEFENSE_PLATFORM_C);
                        state->step++;
                    }
                }
            }
    }
}

/* 0x800E7544 */
void UpdateRuminoaB_GuildOffice(StageEventState *state)
{
    switch (state->step) {
        case 0:
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            if (IsGameFlagSet(FLAG_IN_DIGGER_TEST)) {
                AdjustEntityLife(&g_player, (int16_t)g_player.maxLife + 1);
                BeginDialogueAtPosition(0, 0, 0, 0, MESSAGE_RUMINOA_B_DIGGER_TEST_FAILED);
                ClearGameFlag(FLAG_IN_DIGGER_TEST);
                state->step = 2;
                return;
            }
            state->step++;
            break;
        case 1:
            if (IsGameFlagSet(FLAG_IN_DIGGER_TEST) && g_dialogueEvent.active == 0) {
                SavePlayerTransientState();
                ClearGameFlag(FLAG_DIGGER_TEST_BEGUN);
                BeginDialogueAtPosition(0, 0, 0xb, 0, MESSAGE_RUMINOA_B_GO_TO_DIGGER_TEST);
                return;
            }
            break;
        case 2:
            if (g_dialogueEvent.active == 0) {
                ClearGameFlag(FLAG_QUIT_DIGGER_TEST);
                if (IsGameFlagSet(FLAG_DIGGER_TEST_PASSED)) {
                    g_gameplayState.difficulty++;
                    SetDifficulty(g_gameplayState.difficulty);
                    switch (g_gameplayState.difficulty) {
                        case 2:
                            ClearGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_B_LICENSE);
                            SetGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_A_LICENSE);
                            ClearGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_S_LICENSE);
                            AdjustReputation(3000);
                            break;
                        case 3:
                            ClearGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_B_LICENSE);
                            ClearGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_A_LICENSE);
                            SetGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_S_LICENSE);
                            AdjustReputation(8000);
                            break;
                    }
                }
                state->step = 1;
                return;
            }
            break;
    }
}

/* 0x800E77F4 */
void UpdateRuminoaB_Area3(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        if (IsGameFlagSet(FLAG_RUMINOA_B_AREA3_PIG_SPAWNS))
            SpawnStageEntities(g_ruminoaBArea3Pig, 1);
        ++state->step;
    }
}

/* 0x800E71E0 */
void SetupRuminoaB(void)
{
    g_actorTypes = g_ruminoaBActorTypes;
    g_modelTypes = g_ruminoaBModelTypes;
    g_objectTypes = g_ruminoaAObjectTypes;
    g_unitTypes = g_ruminoaAUnitTypes;
    g_smallTypes = g_ruminoaASmallTypes;
    g_stageSpawnTriggers = g_ruminoaBSpawnTriggers;
    g_stageSpawnGroups = g_ruminoaBSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_ruminoaBEventScenes;
    g_stageEventScene08 = RunShopScene;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    if ((g_gameplayState.storyProgress == 6 && IsGameFlagSet(FLAG_NINO_BATTLE_STARTED)) ||
        (g_gameplayState.storyProgress == 9 && IsGameFlagSet(FLAG_NINO_SECOND_BATTLE_STARTED)))
        SetupStageAudio(MUSIC_NINO_ISLAND_CRISIS, 0);
    else
        SetupStageAudio(MUSIC_NINO_ISLAND, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapNinoIsland;
}

/* 0x800E7494 */
void UpdateRuminoaB(void)
{
    StageAreaUpdate **areaUpdates = g_ruminoaBAreaUpdates;
    unsigned progress = g_gameplayState.storyProgress;
    unsigned area = g_gameplayState.location.bytes.area;
    areaUpdates[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (IsGameFlagSet(FLAG_SHOP_REQUESTED))
        SetupEventScene(EVENT_SCENE_SHOP);
}

/* 0x800E7330 */
void EnterRuminoaB_Area(int mode)
{
    LoadMapRenderHeader(&g_ruminoaBMapTileTextures, g_ruminoaBFogLevels,
                        &g_ruminoaBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_ruminoaBBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_ruminoaBBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_ruminoaBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_ruminoaBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareNinoIslandArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_ruminoaBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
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

/* 0x800E7524 */
void KeepDoorsUnlocked(StageEventState *state)
{
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
}
