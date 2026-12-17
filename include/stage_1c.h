#ifndef MML2_STAGE_1C_H
#define MML2_STAGE_1C_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "stage_tables.h"

#define EVENT_SCENE_STAGE1C 0x13

extern ActorFunc *g_stage1CActorTypes[];
extern ModelFunc *g_stage1CModelTypes[];
extern SceneObjectFunc g_stage1CObjectTypes[];
extern UnitFunc g_stage1CUnitTypes[];
extern SmallEntityFunc g_stage1CSmallTypes[];
extern SpawnTrigger *g_stage1CSpawnTriggers[];
extern GroupSpawn *g_stage1CSpawnGroups[];
extern AreaDoor *g_stage1CAreaDoors[];
extern AreaCamera g_stage1CAreaCameras[];
extern uint32_t g_stage1CAreaFogLevels[][32];
extern MapRenderSettings g_stage1CAreaDrawSettings[];
extern MapTileTextures g_stage1CMapTileTextures;
extern BackgroundLayerSettings **g_stage1CBackgroundLayers[];
extern uint32_t *g_stage1CBackdrops[];
extern EntitySpawn *g_stage1CAreaEntities[6];

#endif
