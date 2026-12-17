#ifndef MML2_YOSYONKE_B_H
#define MML2_YOSYONKE_B_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "auto_nav.h"
#include "callbacks.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "texture_value_animation.h"
#include "stage_tables.h"

extern ActorFunc *g_yosyonkeBActorTypes[];
extern ModelFunc *g_yosyonkeBModelTypes[];
extern SceneObjectFunc g_yosyonkeBObjectTypes[];
extern UnitFunc g_yosyonkeBUnitTypes[32];
extern SmallEntityFunc g_yosyonkeBSmallTypes[5];
extern SpawnTrigger *g_yosyonkeBSpawnTriggers[];
extern GroupSpawn *g_yosyonkeBSpawnGroups[];
extern StagePaletteFade g_yosyonkeBPaletteFades[];
extern EventSceneStepFunc g_yosyonkeBEventScenes[];
extern AreaDoor *g_yosyonkeBAreaDoors[];
extern AreaCamera g_yosyonkeBAreaCameras[];
extern MapRenderSettings g_yosyonkeBAreaDrawSettings[];
extern MapTileTextures g_yosyonkeBMapTileTextures;
extern uint8_t g_yosyonkeBFogLevels[];
extern TextureValueAnimation g_yosyonkeBArea2MapAnimationSequences[];
extern uint8_t g_yosyonkeBArea2MapAnimations[];
extern BackgroundLayerSettings **g_yosyonkeBBackgroundLayers[];
extern uint32_t *g_yosyonkeBBackdrops[];
extern EntitySpawn *g_yosyonkeBAreaEntities[5];
extern uint32_t g_yosyonkeBAutoNavAreas[24];
extern AutoNavMarker g_yosyonkeBAutoNavExits[46];
extern EntitySpawn g_yosyonkeBGeneralStorePeople[2];
extern EntitySpawn g_yosyonkeBArea2EarlyPeople[2];
extern EntitySpawn g_yosyonkeBArea3Entities[1];
extern EntitySpawn g_yosyonkeBArea4Entities[1];
extern EntitySpawn g_yosyonkeBGeneralStoreCandleFlames[3];
extern EntitySpawn g_yosyonkeBArea2And4CandleFlames[3];

void PrepareYosyonkeB_Area(void);

#endif
