#include "background_layer_data.h"
#include "area_transition.h"
#include "elysium_masters_room.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "scene_data.h"
#include "yosyonke_city.h"
#include "sound_names.h"
#include "elysium_map.h"
#include "message_ids.h"
#include "trigger_spawner.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* 0x800E7154 */
void SetupElysiumMastersRoom(void)
{
    g_actorTypes = g_elysiumMastersRoomActorTypes;
    g_modelTypes = g_elysiumMastersRoomModelTypes;
    g_objectTypes = g_elysiumMastersRoomObjectTypes;
    g_unitTypes = g_elysiumMastersRoomUnitTypes;
    g_smallTypes = g_elysiumMastersRoomSmallTypes;
    g_stageSpawnTriggers = g_elysiumMastersRoomSpawnTriggers;
    g_stageSpawnGroups = g_elysiumMastersRoomSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_elysiumMastersRoomEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_NONE, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapElysium;
}

/* 0x800E73A4 */
void UpdateElysiumMastersRoom(void)
{
    if (g_stageEventStep == 0) {
        SpawnStageEntities(&g_elysiumMastersRoomNpc, 1);
        g_stageEventStep++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* clang-format off */
/* 0x800EB274 */
EntitySpawn g_elysiumMastersRoomNpc =
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU }, -192, -161, -640, 3840 };
/* clang-format on */

extern MapTileTextures g_elysiumMastersRoomMapTileTextures;
extern uint32_t g_elysiumMastersRoomFogLevels[];
extern MapRenderSettings g_elysiumMastersRoomAreaDrawSettings[];
extern BackgroundLayerSettings **g_elysiumMastersRoomBackgroundLayers[];
extern uint32_t *g_elysiumMastersRoomBackdrops[];
extern EntitySpawn *g_elysiumMastersRoomAreaEntities[1];
extern AreaCamera g_elysiumMastersRoomAreaCameras[];
extern AreaDoor *g_elysiumMastersRoomAreaDoors[];

/* 0x800E7244 */
void EnterElysiumMastersRoomArea(int mode)
{
    LoadMapRenderHeader(&g_elysiumMastersRoomMapTileTextures, g_elysiumMastersRoomFogLevels,
                        &g_elysiumMastersRoomAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_elysiumMastersRoomBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_elysiumMastersRoomBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_elysiumMastersRoomAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_elysiumMastersRoomAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_elysiumMastersRoomAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}
