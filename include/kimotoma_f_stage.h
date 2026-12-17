#ifndef MML2_KIMOTOMA_F_STAGE_H
#define MML2_KIMOTOMA_F_STAGE_H
#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "callbacks.h"
#include "entity_pool_updates.h"
#include "map_render_settings.h"
#include "stage_data.h"
#include "stage_loading.h"
#include "main_disc.h"
void PrepareKimotomaF_Area(void);
extern ActorFunc *g_kimotomaFActorTypes[];
extern ModelFunc *g_kimotomaFModelTypes[];
extern SceneObjectFunc g_kimotomaFObjectTypes[32];
extern UnitFunc g_kimotomaFUnitTypes[];
extern SmallEntityFunc g_kimotomaFSmallTypes[41];
extern SpawnTrigger *g_kimotomaFSpawnTriggers[];
extern GroupSpawn *g_kimotomaFSpawnGroups[];
extern WalkRoutePoint *g_kimotomaFWalkRoutes[];
extern EventSceneStepFunc g_kimotomaFEventScenes[];
extern MainDiscSegment g_kimotomaFVoiceClips[];
extern MainDiscSegment g_kimotomaFVoiceClipsHigh[];
extern AreaCamera g_kimotomaFAreaCameras[];
extern MapRenderSettings g_kimotomaFAreaDrawSettings[];
extern MapTileTextures g_kimotomaFMapTileTextures;
extern uint32_t g_kimotomaFFogLevels[];
extern BackgroundLayerSettings **g_kimotomaFBackgroundLayers[];
extern uint32_t *g_kimotomaFBackdrops[];
extern EntitySpawn *g_kimotomaFAreaEntities[5];
extern AreaDoor *g_kimotomaFAreaDoors[];
extern uint32_t g_kimotomaFEarlyAutoNavAreas[25];
extern AutoNavMarker g_kimotomaFEarlyAutoNavExits[50];
extern SmallEntityFunc g_servbotMoleSpawnerStates[3];
void UpdateServbotMoleSpawner(SmallEntity *self);

#endif
