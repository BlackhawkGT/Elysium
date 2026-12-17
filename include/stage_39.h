#ifndef MML2_STAGE_39_H
#define MML2_STAGE_39_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"
#include "entity_pool_updates.h"
#include "main_disc.h"
#include "stage_loading.h"
#include "stage_tables.h"
#include "trigger_spawner.h"

extern ActorFunc *g_stage39ActorTypes[];
extern ModelFunc *g_stage39ModelTypes[];
extern UnitFunc g_stage39UnitTypes[];
extern SpawnTrigger *g_stage39SpawnTriggers[];
extern GroupSpawn *g_stage39SpawnGroups[];
extern EventSceneStepFunc g_stage53EventScenes[];
extern EventSceneStepFunc g_stage54EventScenes[];
extern AreaDoor *g_stage39AreaDoors[];
extern AreaCamera g_stage39AreaCameras[];
extern MapRenderSettings g_stage39AreaDrawSettings[];
extern MapTileTextures g_stage39MapTileTextures;
extern uint32_t g_stage39FogLevels[];
extern BackgroundLayerSettings **g_stage39BackgroundLayers[];
extern uint32_t *g_stage39Backdrops[];
extern EntitySpawn *g_stage39AreaEntities[];

#endif
