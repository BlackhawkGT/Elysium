#ifndef MML2_KITO_VILLAGE_H
#define MML2_KITO_VILLAGE_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "map_render_settings.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "stage_tables.h"
#include "walk_routes.h"

/* A square of texture memory that is rolled up and down by a sine wave every frame. */
typedef struct WavingTextureSetting {
    uint8_t page;
    uint8_t size;
    uint8_t _02[2];
    uint8_t destinationX;
    uint8_t destinationY;
    uint8_t sourceX;
    uint8_t sourceY;
} WavingTextureSetting;

extern WavingTextureSetting g_kitoVillageWavingTexture;

extern ActorFunc *g_kitoVillageActorTypes[];
extern ModelFunc *g_kitoVillageModelTypes[];
extern Handler g_kitoVillageSmallTypes[27];
extern SpawnTrigger *g_kitoVillageSpawnTriggers[];
extern GroupSpawn *g_kitoVillageSpawnGroups[];
extern WalkRoutePoint *g_kitoVillageWalkRoutes[];
extern EventSceneStepFunc g_kitoVillageEventScenes[];
extern MapTileTextures g_kitoVillageMapTileTextures;
extern uint32_t g_kitoVillageAreaFogLevels[64];
extern MapRenderSettings g_kitoVillageAreaDrawSettings[];
extern BackgroundLayerSettings **g_kitoVillageBackgroundLayers[];
extern uint32_t *g_kitoVillageBackdrops[2];
extern EntitySpawn *g_kitoVillageAreaEntities[];
extern AreaCamera g_kitoVillageAreaCameras[];
extern AreaDoor *g_kitoVillageAreaDoors[];
extern EntitySpawn g_kitoVillageLateVillagers[4];

void PrepareKitoVillageArea(void);
void UpdateKitoVillageWavingTexture(void);

#endif
