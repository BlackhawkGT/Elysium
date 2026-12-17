#ifndef MML2_STAGE_00_H
#define MML2_STAGE_00_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "entity_spawn.h"
#include "stage_tables.h"

extern ActorFunc *g_stage00ActorTypes[];
extern ModelFunc *g_stage00ModelTypes[];
extern SceneObjectFunc g_stage00ObjectTypes[5];
extern UnitFunc g_stage00UnitTypes[];
extern SmallEntityFunc g_stage00SmallTypes[];
extern SpawnTrigger *g_stage00SpawnTriggers[];
extern GroupSpawn *g_stage00SpawnGroups[];
extern EventSceneStepFunc g_stage00EventScenes[];
extern MapTileTextures g_stage00MapTileTextures;
extern uint32_t g_stage00AreaFogLevels[2][32];
extern MapRenderSettings g_stage00AreaDrawSettings[];
extern TextureValueAnimation g_stage00Area1MapAnimationSequences[];
extern uint32_t g_stage00Area1MapAnimations[59];
extern BackgroundLayerSettings **g_stage00BackgroundLayers[];
extern uint32_t *g_stage00Backdrops[2];
extern EntitySpawn *g_stage00AreaEntities[];
extern AreaCamera g_stage00AreaCameras[];

#endif
