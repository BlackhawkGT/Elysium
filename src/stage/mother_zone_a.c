#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_data.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "callbacks_entity.h"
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
#include "map_piece.h"
#include "message_ids.h"
#include "mother_zone.h"
#include "mother_zone_map.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "world_units.h"

extern StageAreaUpdate g_motherZoneAAreaUpdates[];

extern MapTileTextures g_motherZoneAMapTileTextures;
extern uint32_t g_motherZoneAFogLevels[];
extern MapRenderSettings g_motherZoneAAreaDrawSettings[];
extern BackgroundLayerSettings **g_motherZoneABackgroundLayers[];
extern uint32_t *g_motherZoneABackdrops[];
extern EntitySpawn *g_motherZoneAAreaEntities[];
extern AreaCamera g_motherZoneAAreaCameras[];
extern AreaDoor *g_motherZoneAAreaDoors[];

/* 0x800E7564 */
void UpdateMotherZoneA_Area2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            state->step = 1;
            if (!IsGameFlagSet(FLAG_MOTHER_ZONE_A_AREA2_CLEARED)) {
                SetGameFlag(FLAG_ALL_DOORS_LOCKED);
                SpawnStageEntities(g_motherZoneAArea2Entities, 5);
            }
        case 1:
            if (IsGameFlagSet(FLAG_MOTHER_ZONE_A_AREA2_CLEARED)) {
                ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            }
            break;
    }
}

/* 0x800E7478 */
void UpdateMotherZoneA_Area0(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            state->step++;
            state->subStep = 20;
            break;
        case 1:
            if (--state->subStep == 0) {
                state->step++;
                if (!IsGameFlagSet(FLAG_MOTHER_ZONE_A_HINT_10_SHOWN)) {
                    SetGameFlag(FLAG_MOTHER_ZONE_A_HINT_10_SHOWN);
                    SpawnElysiumMessageTrigger(0, MESSAGE_MOTHER_ZONE_A_GRAVITY_NORMAL);
                    return;
                }
            }
            break;
    }
}

/* 0x800E71C4 */
void SetupMotherZoneA(void)
{
    g_actorTypes = g_motherZoneAActorTypes;
    g_modelTypes = g_motherZoneAModelTypes;
    g_objectTypes = g_motherZoneAObjectTypes;
    g_unitTypes = g_motherZoneAUnitTypes;
    g_smallTypes = g_motherZoneASmallTypes;
    g_stageSpawnTriggers = g_motherZoneASpawnTriggers;
    g_stageSpawnGroups = g_motherZoneASpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_motherZoneAPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_motherZoneAEventScenes;
    g_stageVoiceClips = g_motherZoneAVoiceClips;
    g_stageVoiceClipsHigh = g_motherZoneAVoiceClipsHigh;
    SetupStageAudio(MUSIC_MOTHER_ZONE, 1);
    g_stageMapDrawer = DrawMapMotherZone;
    g_minimapDrawer = DrawMinimapMotherZone;
}

/* 0x800E7434 */
void UpdateMotherZoneA(void)
{
    g_motherZoneAAreaUpdates[g_currentArea](&g_stageEventState);
}

/* 0x800E72D4 */
void EnterMotherZoneA_Area(int mode)
{
    LoadMapRenderHeader(&g_motherZoneAMapTileTextures, g_motherZoneAFogLevels,
                        &g_motherZoneAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_motherZoneABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_motherZoneABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_motherZoneAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_motherZoneAAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_motherZoneAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800E7534 */
void MotherZoneA_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E760C */
void MotherZoneA_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E763C */
void MotherZoneA_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}
