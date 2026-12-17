#ifndef MML2_STAGE_49_H
#define MML2_STAGE_49_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"
#include "stage_loading.h"
#include "trigger_spawner.h"

extern AreaDoor *g_stage49AreaDoors[];
extern AreaCamera g_stage49AreaCameras[];
extern uint32_t g_stage49AreaFogLevels[][32];
extern MapRenderSettings g_stage49AreaDrawSettings[];
extern MapTileTextures g_stage49MapTileTextures;
extern BackgroundLayerSettings **g_stage49BackgroundLayers[];
extern uint32_t *g_stage49Backdrops[];
extern EntitySpawn *g_stage49AreaEntities[4];

#endif
