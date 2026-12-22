#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_data.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "dialogue_event.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "message_ids.h"
#include "mother_zone.h"
#include "mother_zone_map.h"
#include "player.h"
#include "save_data_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "trigger_spawner.h"

/* clang-format off */
/* 0x800FAAE4 */
EntitySpawn g_motherZoneDArea3Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02                   , 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU },  240,    0, -1032, 2048 }, /* Townsperson */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x40, 0, 0, 0, { 0, 0, 0, 0 }  , -200, -184,  -200,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x40, 0, 0, 0, { 0, 0, 0, 0 }  , -200, -184,   200, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x40, 0, 0, 0, { 0, 0, 0, 0 }  ,  200, -184,   200, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x40, 0, 0, 0, { 0, 0, 0, 0 }  ,  200, -184,  -200, 3072 },
};
/* clang-format on */

extern StageAreaUpdate g_motherZoneDAreaUpdates[];

extern MapTileTextures g_motherZoneDMapTileTextures;
extern uint32_t g_motherZoneDFogLevels[];
extern MapRenderSettings g_motherZoneDAreaDrawSettings[];
extern BackgroundLayerSettings **g_motherZoneDBackgroundLayers[];
extern uint32_t *g_motherZoneDBackdrops[];
extern EntitySpawn *g_motherZoneDAreaEntities[];
extern AreaCamera g_motherZoneDAreaCameras[];
extern AreaDoor *g_motherZoneDAreaDoors[];

/* 0x800E7704 */
void UpdateMotherZoneD_Library(StageEventState *state)
{
    switch (state->step) {
        case 0:
            ClearGameFlag(0x680);
            ClearGameFlag(FLAG_MOTHER_ZONE_SERA_FIRST_FORM_DEFEATED);
            state->step++;
        case 1:
            if (IsGameFlagSet(0x680) && g_dialogueEvent.active == 0) {
                StartEventScene(EVENT_SCENE_MOTHER_ZONE_6B);
                state->step++;
                return;
            }
            break;
        case 2:
            if (IsGameFlagSet(FLAG_MOTHER_ZONE_SERA_FIRST_FORM_DEFEATED)) {
                StartEventScene(EVENT_SCENE_MOTHER_ZONE_6C);
                state->step++;
                return;
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E72AC */
void SetupMotherZoneD(void)
{
    g_actorTypes = g_motherZoneDActorTypes;
    g_modelTypes = g_motherZoneDModelTypes;
    g_objectTypes = g_motherZoneDObjectTypes;
    g_unitTypes = g_motherZoneDUnitTypes;
    g_smallTypes = g_motherZoneDSmallTypes;
    g_stageSpawnTriggers = g_motherZoneDSpawnTriggers;
    g_stageSpawnGroups = g_motherZoneDSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_motherZoneDPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_motherZoneDEventScenes;
    g_stageVoiceClips = g_motherZoneDVoiceClips;
    g_stageVoiceClipsHigh = g_motherZoneDVoiceClipsHigh;
    SetupStageAudio(MUSIC_MOTHER_ZONE_D, 1);
    g_stageMapDrawer = DrawMapMotherZone;
    g_minimapDrawer = DrawMinimapMotherZone;
}

/* 0x800E75F0 */
void UpdateMotherZoneD_Area3(StageEventState *state)
{
    SaveData *save;
    switch (state->step) {
        case 0:
            SpawnStageEntities(g_motherZoneDArea3Entities, 5);
            if (!IsGameFlagSet(FLAG_MOTHER_ZONE_D_AREA3_DOOR_1_UNLOCKED)) {
                SetGameFlag(FLAG_DOOR_LOCKED(1));
            }
            state->step++;
        case 1:
            if (IsGameFlagSet(FLAG_MOTHER_ZONE_D_AREA3_DOOR_1_UNLOCKED)) {
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
                state->step++;
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        if (g_playerPosZ.parts.units < -1024) {
            ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
            /* The position and heading are part of the packed save data. */
            save = MOTHER_ZONE_SAVE_BUFFER;
            PackSaveData(MOTHER_ZONE_SAVE_BUFFER);
            save->playerPosition[0] = 240 << 16;
            save->playerPosition[1] = 0;
            save->playerPosition[2] = -858 << 16;
            save->playerHeading = 0;
            ComputeBlockChecksums(MOTHER_ZONE_SAVE_BUFFER);
            SetGameFlag(FLAG_STAGE_SCENE_REQUESTED);
        }
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E751C */
void UpdateMotherZoneD(void)
{
    g_motherZoneDAreaUpdates[g_currentArea](&g_stageEventState);
}

/* 0x800E73BC */
void EnterMotherZoneD_Area(int mode)
{
    LoadMapRenderHeader(&g_motherZoneDMapTileTextures, g_motherZoneDFogLevels,
                        &g_motherZoneDAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_motherZoneDBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_motherZoneDBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_motherZoneDAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_motherZoneDAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_motherZoneDAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800E7560 */
void MotherZoneD_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7590 */
void MotherZoneD_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E75C0 */
void MotherZoneD_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}
