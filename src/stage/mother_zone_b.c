#include "background_layer_data.h"
#include "area_transition.h"
#include "entity.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "flag_names.h"
#include "game_globals.h"
#include "game_macros.h"
#include "mother_zone.h"
#include "manda_ruins_stage.h"
#include "scene_data.h"
#include "sound_names.h"
#include "mother_zone_map.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* 0x800E7AB8 */
SmallEntity *SpawnElysiumMessageTrigger(uint8_t showCondition, uint16_t message)
{
    SmallEntity *messageTrigger = CreateSmallEntity();
    if (messageTrigger) {
        messageTrigger->flags = 1;
        messageTrigger->type = 0x1b;
        messageTrigger->variant = showCondition;
        messageTrigger->extra.gameFlag = -1;
        messageTrigger->spawn.values.spawnValue = message;
        messageTrigger->spawn.settings.spawnSetting3 = 0x12;
    }
    return messageTrigger;
}

/* 0x800E70C8 */
void SetupMotherZoneB(void)
{
    g_actorTypes = g_motherZoneBActorTypes;
    g_modelTypes = g_motherZoneBModelTypes;
    g_objectTypes = g_motherZoneObjectTypes;
    g_unitTypes = g_motherZoneUnitTypes;
    g_smallTypes = g_motherZoneSmallTypes;
    g_stageSpawnTriggers = g_motherZoneBSpawnTriggers;
    g_stageSpawnGroups = g_motherZoneBSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = g_motherZoneBPaletteFades;
    g_cellZones = 0;
    ResetSpawners(4);
    g_stageEventScenes = g_motherZoneBEventScenes;
    g_stageVoiceClips = g_motherZoneVoiceClips;
    g_stageVoiceClipsHigh = g_motherZoneVoiceClipsHigh;
    SetupStageAudio(MUSIC_MOTHER_ZONE, 1);
    g_stageMapDrawer = DrawMapMotherZone;
    g_minimapDrawer = DrawMinimapMotherZone;
}

/* 0x800E7348 */
void UpdateMotherZoneB(void)
{
    if (IsGameFlagSet(FLAG_HIGH_GRAVITY)) {
        g_player.drag = 12;
    } else if (IsGameFlagSet(FLAG_LOW_GRAVITY)) {
        g_player.drag = -8;
    } else {
        g_player.drag = 0;
    }
    g_motherZoneBAreaUpdates[g_currentArea](&g_stageEventState);
}

extern MapTileTextures g_motherZoneBMapTileTextures;
extern uint32_t g_motherZoneBFogLevels[];
extern MapRenderSettings g_motherZoneBAreaDrawSettings[];
extern BackgroundLayerSettings **g_motherZoneBBackgroundLayers[];
extern uint32_t *g_motherZoneBBackdrops[];
extern EntitySpawn *g_motherZoneBAreaEntities[];
extern AreaCamera g_motherZoneBAreaCameras[];
extern AreaDoor *g_motherZoneBAreaDoors[];

/* 0x800E71D8 */
void EnterMotherZoneB_Area(int mode)
{
    LoadMapRenderHeader(&g_motherZoneBMapTileTextures, g_motherZoneBFogLevels,
                        &g_motherZoneBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_motherZoneBBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_motherZoneBBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_motherZoneBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_motherZoneBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareMotherZoneB_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_motherZoneBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}
