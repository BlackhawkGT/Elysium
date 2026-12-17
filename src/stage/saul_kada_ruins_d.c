#include "background_layer_data.h"
#include "area_transition.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "dialogue_event.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "map_piece.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "saul_kada_ruins_de_loading.h"
#include "saul_kada_ruins_loading.h"
#include "manda_ruins_stage.h"
#include "flag_names.h"
#include "sound_names.h"
#include "saul_kada_ruins_map.h"
#include "trigger_spawner.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* 0x800E74E4 */
void UpdateSaulKadaRuinsD_Area0(StageEventState *state)
{
    /* Steps 2 and 3 read Wojigairon from entities[0] without checking that step 1 spawned it. */
    switch (state->step) {
        case 0:
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_FLAMES_LIT) == 0 &&
                IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_B_RELEASED) != 0 &&
                IsGameFlagSet(FLAG_SAUL_KADA_RUINS_SECURITY_C_RELEASED) != 0) {
                SetGameFlag(FLAG_SAUL_KADA_RUINS_B_FLAMES_LIT);
            }
            if (!IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FIRST_FLOOR_KEY)) {
                SetGameFlag(FLAG_DOOR_LOCKED(3));
                SetGameFlag(FLAG_DOOR_LOCKED(2));
                state->step = 1;
                break;
            }
            SpawnStageEntities(g_saulKadaRuinsDArea0Units, 2);
            state->step = 6;
            break;
        case 1:
            if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_D_ENTRY_SCENE_SEEN)) {
                StartEventScene(EVENT_SCENE_SAUL_KADA_RUINS_2D);
                SetGameFlag(FLAG_SAUL_KADA_RUINS_D_ENTRY_SCENE_SEEN);
            } else {
                if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON)) {
                    SpawnStageEntities(g_saulKadaRuinsDWojigaironFight, 5);
                    SpawnStageEntities(g_saulKadaRuinsDFightMessageTrigger, 1);
                }
            }
            state->step = 2;
            /* fall through */
        case 2:
            if (IsGameFlagSet(0x584) == 0 && (state->entities[0].actor != 0 ? state->entities[0].actor->animation : 0) == 30) {
                SetGameFlag(0x5b1);
            }
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_CENTRAL_DOORS_UNLOCKED)) {
                ClearGameFlag(FLAG_DOOR_LOCKED(3));
                ClearGameFlag(FLAG_DOOR_LOCKED(2));
                state->step = 3;
            }
            /* fall through */
        case 3:
            if (IsGameFlagSet(0x584) == 0 && (state->entities[0].actor != 0 ? state->entities[0].actor->animation : 0) == 30) {
                SetGameFlag(0x5b1);
            }
            if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON)) {
                SetGameFlag(FLAG_DOOR_LOCKED(3));
                SetGameFlag(FLAG_ALL_DOORS_LOCKED);
                SetGameFlag(FLAG_DOOR_LOCKED(2));
                SpawnStageEntities(g_saulKadaRuinsDWojigairon, 1);
                SpawnStageEntities(g_saulKadaRuinsDAfterFightMessageTrigger, 1);
                SpawnStageEntities(g_saulKadaRuinsDArea0Units, 2);
                state->step = 4;
            }
            /* fall through */
        case 4:
            if (g_dialogueEvent.active == 0 && IsGameFlagSet(FLAG_WOJIGAIRON_DEFEATED) != 0) {
                StartEventScene(EVENT_SCENE_SAUL_KADA_RUINS_2F);
                state->step = 5;
            }
            if (IsGameFlagSet(FLAG_WOJIGAIRON_BELOW_TWO_THIRDS_LIFE) != 0 &&
                IsGameFlagSet(FLAG_SAUL_KADA_RUINS_D_MESSAGE_19_SHOWN) == 0 && GetMessageBoxStatus(2) == 0) {
                OpenMessageBox(2, g_loadedMessages, 0x19);
                SetGameFlag(FLAG_SAUL_KADA_RUINS_D_MESSAGE_19_SHOWN);
            }
            /* fall through */
        case 5:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FIRST_FLOOR_KEY)) {
                ClearGameFlag(FLAG_DOOR_LOCKED(3));
                ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
                ClearGameFlag(FLAG_DOOR_LOCKED(2));
                state->step = 6;
            }
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E71CC */
void SetupSaulKadaRuinsD(void)
{
    g_actorTypes = g_saulKadaRuinsDActorTypes;
    g_modelTypes = g_saulKadaRuinsDModelTypes;
    g_objectTypes = g_saulKadaRuinsDObjectTypes;
    g_unitTypes = g_saulKadaRuinsDUnitTypes;
    g_smallTypes = g_saulKadaRuinsDSmallTypes;
    g_stageSpawnTriggers = g_saulKadaRuinsDSpawnTriggers;
    g_stageSpawnGroups = g_saulKadaRuinsDSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_saulKadaRuinsDPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0x11);
    g_stageEventScenes = g_saulKadaRuinsDEventScenes;
    g_stageVoiceClips = g_saulKadaRuinsDVoiceClips;
    g_stageVoiceClipsHigh = g_saulKadaRuinsDVoiceClipsHigh;
    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_FIRST_FLOOR_KEY))
        SetupStageAudio(MUSIC_SAUL_KADA_RUINS, 1);
    else if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_D_ENTRY_SCENE_SEEN))
        SetupStageAudio(MUSIC_WOJIGAIRON_BATTLE, 1);
    else
        SetupStageAudio(0, 1);
    g_stageMapDrawer = DrawMapSaulKadaRuins;
    g_minimapDrawer = DrawMinimapSaulKadaRuins;
}

/* clang-format off */
/* 0x800F66A8 */
EntitySpawn g_saulKadaRuinsDFightMessageTrigger[1] = {
    { ENTITY_ACTIVE, 7, SPAWN_SMALL, 0x02, 0x1B, 0, 7, 0, { 22, 0, 13, 0 }, 1457, -1, -1, 0x584 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F666C */
EntitySpawn g_saulKadaRuinsDWojigairon[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x45, 0, 0, 0, { 0, 0, 0, 0 }, 512, 0, 512, 1024 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F6608 */
EntitySpawn g_saulKadaRuinsDWojigaironFight[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02            , 0x45, 0, 0, 0, { 0, 0, 0, 0 }      , 512, 0, 512, 1024 },
    { ENTITY_ACTIVE                 , 1, SPAWN_UNIT , SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 192, 112, 112, 0 },   0, 0,   0,    0 },
    { ENTITY_ACTIVE                 , 2, SPAWN_SMALL, 0x00            , 0x16, 0, 2, 0, { 2, 0, 0, 0 }      ,   0, 0,   0,    0 },
    { ENTITY_ACTIVE                 , 3, SPAWN_SMALL, 0x00            , 0x1A, 0, 0, 0, { 0, 0, 0, 0 }      ,   0, 0,   0,    0 },
    { ENTITY_ACTIVE                 , 4, SPAWN_UNIT , 0x00            , 0x02, 0, 0, 0, { 13, 0, 0, 0 }     ,   0, 0,   0,    0 },
};
/* clang-format on */

extern MapTileTextures g_saulKadaRuinsDMapTileTextures;
extern uint32_t g_saulKadaRuinsDFogLevels[];
extern MapRenderSettings g_saulKadaRuinsDAreaDrawSettings[];
extern BackgroundLayerSettings **g_saulKadaRuinsDBackgroundLayers[];
extern uint32_t *g_saulKadaRuinsDBackdrops[];
extern EntitySpawn *g_saulKadaRuinsDAreaEntities[];
extern AreaCamera g_saulKadaRuinsDAreaCameras[];
extern AreaDoor *g_saulKadaRuinsDAreaDoors[];

/* 0x800E72FC */
void EnterSaulKadaRuinsD_Area(int mode)
{
    LoadMapRenderHeader(&g_saulKadaRuinsDMapTileTextures, g_saulKadaRuinsDFogLevels,
                        &g_saulKadaRuinsDAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_saulKadaRuinsDBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_saulKadaRuinsDBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_saulKadaRuinsDAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_saulKadaRuinsDAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_saulKadaRuinsDAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}
