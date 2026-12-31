#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_data.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "entity_variant_dispatch.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "main_video_task.h"
#include "mother_zone.h"
#include "mother_zone_map.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"

extern StageAreaUpdate g_motherZoneCAreaUpdates[];

extern ActorFunc *g_motherZoneCActorTypes[];
extern ModelFunc *g_motherZoneCModelTypes[];
extern StagePaletteFade g_motherZoneCPaletteFades[];
extern GroupSpawn *g_motherZoneCSpawnGroups[];
extern SpawnTrigger *g_motherZoneCSpawnTriggers[];

extern MapTileTextures g_motherZoneCMapTileTextures;
extern uint32_t g_motherZoneCFogLevels[];
extern MapRenderSettings g_motherZoneCAreaDrawSettings[];
extern BackgroundLayerSettings **g_motherZoneCBackgroundLayers[];
extern uint32_t *g_motherZoneCBackdrops[];
extern EntitySpawn *g_motherZoneCAreaEntities[];
extern AreaCamera g_motherZoneCAreaCameras[];
extern AreaDoor *g_motherZoneCAreaDoors[];

/* 0x800E74E0 */
void UpdateMotherZoneC_Area1(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    switch (state->step) {
        case 0:
            state->step++;
            if (!IsGameFlagSet(FLAG_MOTHER_ZONE_C_AREA1_CLEARED)) {
                SetGameFlag(FLAG_ALL_DOORS_LOCKED);
                SpawnCountingGroup(0);
            }
        case 1:
            if (IsGameFlagSet(FLAG_MOTHER_ZONE_C_AREA1_CLEARED)) {
                ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            }
            break;
    }
}

/* 0x800E746C */
void UpdateMotherZoneC(void)
{
    g_motherZoneCAreaUpdates[g_currentArea](&g_stageEventState);
}

/* 0x800E71FC */
void SetupMotherZoneC(void)
{
    g_actorTypes = g_motherZoneCActorTypes;
    g_modelTypes = g_motherZoneCModelTypes;
    g_objectTypes = g_motherZoneCMotherZoneObjectTypes;
    g_unitTypes = g_motherZoneCMotherZoneUnitTypes;
    g_smallTypes = g_motherZoneCMotherZoneSmallTypes;
    g_stageSpawnTriggers = g_motherZoneCSpawnTriggers;
    g_stageSpawnGroups = g_motherZoneCSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_motherZoneCPaletteFades;
    g_cellZones = 0;
    ResetSpawners(4);
    g_stageEventScenes = g_motherZoneBEventScenes;
    g_stageVoiceClips = g_motherZoneCMotherZoneVoiceClips;
    g_stageVoiceClipsHigh = g_motherZoneCMotherZoneVoiceClipsHigh;
    SetupStageAudio(MUSIC_MOTHER_ZONE, 1);
    g_stageMapDrawer = DrawMapMotherZone;
    g_minimapDrawer = DrawMinimapMotherZone;
}

/* 0x800E730C */
void EnterMotherZoneC_Area(int mode)
{
    LoadMapRenderHeader(&g_motherZoneCMapTileTextures, g_motherZoneCFogLevels,
                        &g_motherZoneCAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_motherZoneCBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_motherZoneCBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_motherZoneCAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_motherZoneCAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_motherZoneCAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800E74B0 */
void MotherZoneC_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E757C */
void MotherZoneC_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E75AC */
void MotherZoneC_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E75DC */
void MotherZoneC_CheckEventSceneRequest4(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E760C */
void MotherZoneC_CheckEventSceneRequest5(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

extern SmallEntityFunc g_motherZoneCFadeTriggerStates[];

/* 0x800EF304 */
void UpdateMotherZoneCFadeTrigger(SmallEntity *self)
{
    g_motherZoneCFadeTriggerStates[self->state](self);
}

extern SmallEntityFunc g_motherZoneCSpawnerVariants[];

/* 0x800EF374 */
void MotherZoneC_RunSpawnerKind(SmallEntity *self)
{
    ENTITY_HANDLER(self, g_motherZoneCSpawnerVariants, variant)(self);
}

/* 0x800EF3B8 */
void MotherZoneC_WhiteOutAfterWojigairon(SmallEntity *self)
{
    uint16_t timer;
    if (IsGameFlagSet(FLAG_MOTHER_ZONE_C_AREA1_CLEARED))
        return;
    switch (self->step) {
        case 0:
            if (IsGameFlagSet(FLAG_MOTHER_ZONE_WOJIGAIRON_DEFEATED)) {
                self->spawn.values.spawnValue = 90;
                ++self->step;
            }
            return;
        case 1:
            timer = (uint16_t)self->spawn.values.spawnValue;
            if (!self->spawn.values.spawnValue) {
                StartScreenFade(FADE_OUT_TO_WHITE, 0);
                self->spawn.values.spawnValue = 10;
                ++self->step;
            } else
                self->spawn.values.spawnValue = timer - 1;
            return;
        case 2:
            if (g_screenFadeDirection)
                return;
            timer = (uint16_t)self->spawn.values.spawnValue;
            if (!self->spawn.values.spawnValue) {
                ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS,
                                   POOLS_REMOVE);
                self->spawn.values.spawnValue = 20;
                ++self->step;
            } else
                self->spawn.values.spawnValue = timer - 1;
        case 3:
            timer = (uint16_t)self->spawn.values.spawnValue;
            if (!self->spawn.values.spawnValue) {
                StartScreenFade(FADE_IN_FROM_WHITE, 0);
                ++self->step;
            } else {
                self->spawn.values.spawnValue = timer - 1;
            }
            return;
        case 4:
            if (!g_screenFadeDirection) {
                g_playerInvincible = 0;
                SetGameFlag(FLAG_MOTHER_ZONE_C_AREA1_CLEARED);
                ++self->step;
            }
            return;
        case 5:
            return;
    }
}
