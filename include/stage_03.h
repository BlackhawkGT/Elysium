#ifndef MML2_STAGE_03_H
#define MML2_STAGE_03_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "entity_spawn.h"
#include "state_tables.h"
#include "main_disc.h"
#include "map_streams.h"
#include "scalar_types.h"
#include "stage_loading.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"

#define EVENT_SCENE_STAGE03 0x4

extern ActorFunc *g_stage03ActorTypes[];
extern ModelFunc *g_stage03ModelTypes[];
extern SceneObjectFunc g_stage03ObjectTypes[];
extern UnitFunc g_stage03UnitTypes[];
extern SmallEntityFunc g_stage03SmallTypes[];
extern SpawnTrigger *g_stage03SpawnTriggers[];
extern GroupSpawn *g_stage03SpawnGroups[];
extern StagePaletteFade g_stage03PaletteFades[];
extern EventSceneStepFunc g_stage03EventScenes[];
extern MapTileTextures g_stage03MapTileTextures;
extern uint32_t g_stage03FogLevels[];
extern MapRenderSettings g_stage03AreaDrawSettings[];
extern TextureValueAnimation g_stage03Area1MapAnimationSequences[];
extern uint32_t g_stage03Area1MapAnimations[17];
extern BackgroundLayerSettings **g_stage03BackgroundLayers[];
extern uint32_t *g_stage03Backdrops[5];
extern EntitySpawn *g_stage03AreaEntities[];
extern AreaCamera g_stage03AreaCameras[];

#endif
