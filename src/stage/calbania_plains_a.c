#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "calbania_island_map.h"
#include "calbania_plains_stage.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "manda_ruins_stage.h"
#include "map_streams.h"
#include "menu_data.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800F5768 */
/* Three pairs of x, y, z and heading spots. */
SpawnSpot g_calbaniaPlainsAJuraidSpots[6] = {
    /* 0 */ { 4414, -396, 4147, 2034 },
    /* 1 */ { -2034, -340, 2683, 3074 },
    /* 2 */ { 5380, -440, 6368, 1623 },
    /* 3 */ { 1637, -185, 1888, 31 },
    /* 4 */ { 1765, -369, 5120, 3725 },
    /* 5 */ { 5057, -308, 3567, 2102 },
};

extern SmallEntityFunc g_mapPieceLifeWatcherStates[];
extern SmallEntityFunc g_calbaniaPlainsBMapPieceLifeWatcherStates[];

/* 0x800EE184 */
void CalbaniaPlainsASpawner_SpawnTwinsAndJuraids(SmallEntity *self)
{
    int i;
    uint32_t pairStart;
    uint32_t random;
    EntitySpawn *spawn;
    ZeroWordRange(&self->data, &self->data.words[1]);
    if (g_storyProgress == 8) {
        if (IsGameFlagSet(0x598) == 0) {
            spawn = &g_calbaniaPlainsAFirstTwin;
            SpawnActorFromSpawnList(spawn, &spawn->x);
            spawn++;
            SpawnActorFromSpawnList(spawn, &spawn->x);
        }
        if (IsGameFlagSet(FLAG_KITO_VILLAGE_SCENE_10_SEEN) != 0) {
            SetGameFlag(0x591);
        }
    }
    random = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
    g_randomSeed = random;
    pairStart = (uint16_t)random % 3 * 2;
    spawn = &g_calbaniaPlainsAJuraid;
    for (i = 0; i < 2; i++) {
        SpawnActorFromSpawnList(spawn, &g_calbaniaPlainsAJuraidSpots[pairStart + i]);
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800E70C0 */
void SetupCalbaniaPlainsA(void)
{
    unsigned i;
    g_actorTypes = g_calbaniaPlainsAActorTypes;
    g_modelTypes = g_calbaniaPlainsAModelTypes;
    g_objectTypes = g_calbaniaPlainsAObjectTypes;
    g_unitTypes = g_calbaniaPlainsAUnitTypes;
    g_smallTypes = g_calbaniaPlainsASmallTypes;
    g_stageSpawnTriggers = g_calbaniaPlainsASpawnTriggers;
    g_stageSpawnGroups = g_calbaniaPlainsASpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = g_calbaniaPlainsACellZones;
    ResetSpawners(0);
    g_stageEventScenes = g_calbaniaPlainsAEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_CALBANIA_PLAINS_A, 0);
    for (i = 0; i < 256; ++i)
        ((uint8_t *)g_lightPattern)[i] = rcossin_tbl[(i * 16 & ANGLE_MASK) * 2] / 80;
    g_minimapDrawer = DrawMinimapCalbaniaIsland;
    g_stageMapDrawer = DrawMapCalbaniaIsland;
}

/* 0x800E73B8 */
void UpdateCalbaniaPlainsA(void)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800EE148 */
void UpdateCalbaniaPlainsASpawner(SmallEntity *self)
{
    g_calbaniaPlainsASpawnerStates[self->state](self);
}

/* 0x800EDDB8 */
void UpdateMapPieceLifeWatcher(SmallEntity *self)
{
    g_mapPieceLifeWatcherStates[self->state](self);
}

void UpdateMapPieceLifeWatcher_CalbaniaPlainsB(SmallEntity *self)
{
    g_calbaniaPlainsBMapPieceLifeWatcherStates[self->state](self);
}

/* 0x800E7224 */
void EnterCalbaniaPlainsA_Area(int mode)
{
    LoadMapRenderHeader(&g_calbaniaPlainsAMapTileTextures, g_calbaniaPlainsAAreaFogLevels,
                        &g_calbaniaPlainsAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_calbaniaPlainsAStageBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_calbaniaPlainsABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_calbaniaPlainsAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_calbaniaPlainsAAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareCalbaniaPlainsArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_calbaniaPlainsAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}

/* 0x800EE128 */
void CalbaniaPlainsA_DespawnSmallEntity(SmallEntity *self)
{
    RemoveSmallEntity(self);
}

/* 0x800EE2C0 */
void CalbaniaPlainsA_DespawnSmallEntity2(SmallEntity *self)
{
    RemoveSmallEntity(self);
}
