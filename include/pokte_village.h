#ifndef MML2_POKTE_VILLAGE_H
#define MML2_POKTE_VILLAGE_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "auto_nav.h"
#include "entity_pool_updates.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "state_tables.h"
#include "entity_spawn.h"
#include "scalar_types.h"
#include "stage_tables.h"
#include "walk_routes.h"

extern ActorFunc *g_pokteVillageActorTypes[];
extern ModelFunc *g_pokteVillageModelTypes[];
extern SceneObjectFunc g_pokteVillageObjectTypes[16];
extern UnitFunc g_pokteVillageUnitTypes[16];
extern SmallEntityFunc g_pokteVillageSmallTypes[16];
extern SpawnTrigger *g_pokteVillageSpawnTriggers[];
extern GroupSpawn *g_pokteVillageSpawnGroups[];
extern WalkRoutePoint *g_pokteVillageWalkRoutes[];
extern EventSceneStepFunc g_pokteVillageEventScenes[];
extern MainDiscSegment g_pokteVillageVoiceClips[];
extern MainDiscSegment g_pokteVillageVoiceClipsHigh[];
extern MapTileTextures g_pokteVillageMapTileTextures;
extern uint32_t g_pokteVillageAreaFogLevels[][32];
extern MapRenderSettings g_pokteVillageAreaDrawSettings[];
extern BackgroundLayerSettings **g_pokteVillageBackgroundLayers[];
extern uint32_t *g_pokteVillageBackdrops[];
extern EntitySpawn *g_pokteVillageAreaEntities[];
extern AreaCamera g_pokteVillageAreaCameras[];
extern AreaDoor *g_pokteVillageAreaDoors[];
extern uint32_t g_pokteVillageAutoNavAreas[];
extern AutoNavMarker g_pokteVillageAutoNavExits[];

void PreparePokteVillageArea(void);

#endif
