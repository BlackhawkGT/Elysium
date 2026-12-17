#ifndef MML2_YOSYONKE_CITY_H
#define MML2_YOSYONKE_CITY_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "auto_nav.h"
#include "callbacks.h"
#include "entity.h"
#include "scalar_types.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "stage_tables.h"
#include "walk_routes.h"

extern ActorFunc *g_yosyonkeCityActorTypes[];
extern ModelFunc *g_yosyonkeCityModelTypes[];
extern SceneObjectFunc g_yosyonkeCityObjectTypes[];
extern UnitFunc g_yosyonkeCityUnitTypes[];
extern SmallEntityFunc g_yosyonkeCitySmallTypes[11];
extern SpawnTrigger *g_yosyonkeCitySpawnTriggers[];
extern GroupSpawn *g_yosyonkeCitySpawnGroups[];
extern WalkRoutePoint *g_yosyonkeCityWalkRoutes[];
extern EventSceneStepFunc g_yosyonkeCityEventScenes[];
extern AreaDoor *g_yosyonkeCityAreaDoors[];
extern AreaCamera g_yosyonkeCityAreaCameras[];
extern MapRenderSettings g_yosyonkeCityAreaDrawSettings[];
extern MapTileTextures g_yosyonkeCityMapTileTextures;
extern uint32_t g_yosyonkeCityFogLevels[32];
extern BackgroundLayerSettings **g_yosyonkeCityBackgroundLayers[];
extern uint32_t *g_yosyonkeCityBackdrops[1];
extern EntitySpawn *g_yosyonkeCityAreaEntities[1];
extern uint32_t g_yosyonkeCityAutoNavAreas[24];
extern AutoNavMarker g_yosyonkeCityAutoNavExits[46];
void PrepareYosyonkeCityArea(void);
void ApplyYosyonkeStoryChanges(void);

#endif
