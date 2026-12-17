#ifndef MML2_STAGE_01_H
#define MML2_STAGE_01_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "stage_loading.h"
#include "entity_pool_updates.h"
#include "stage_tables.h"

#define EVENT_SCENE_STAGE01 0x7

extern ActorFunc *g_stage01ActorTypes[];
extern ModelFunc *g_stage01ModelTypes[];
extern SceneObjectFunc g_stage01ObjectTypes[];
extern UnitFunc g_stage01UnitTypes[];
extern SmallEntityFunc g_stage01SmallTypes[];
extern SpawnTrigger *g_stage01SpawnTriggers[];
extern GroupSpawn *g_stage01SpawnGroups[];
extern EventSceneStepFunc g_stage01EventScenes[];
extern MapTileTextures g_stage01MapTileTextures;
extern uint32_t g_stage01FogLevels[32];
extern MapRenderSettings g_stage01AreaDrawSettings[];
extern BackgroundLayerSettings **g_stage01BackgroundLayers[];
extern uint32_t *g_stage01Backdrops[];
extern EntitySpawn *g_stage01AreaEntities[];
extern AreaCamera g_stage01AreaCameras[];

#endif
