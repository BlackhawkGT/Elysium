#ifndef MML2_SAUL_KADA_DESERT_LOADING_H
#define MML2_SAUL_KADA_DESERT_LOADING_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"
#include "entity_pool_updates.h"
#include "gameplay_active.h"
#include "gameplay_state.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "entity_spawn.h"
#include "scalar_types.h"
#include "stage_tables.h"

extern ActorFunc *g_saulKadaDesertActorTypes[];
extern ModelFunc *g_saulKadaDesertModelTypes[];
extern SceneObjectFunc g_saulKadaDesertObjectTypes[];
extern UnitFunc g_saulKadaDesertUnitTypes[];
extern SmallEntityFunc g_saulKadaDesertSmallTypes[];
extern SpawnTrigger *g_saulKadaDesertSpawnTriggers[];
extern GroupSpawn *g_saulKadaDesertSpawnGroups[];
extern StageEncounters g_saulKadaDesertEncounters;
extern uint8_t g_saulKadaDesertCellZones[];
extern EventSceneStepFunc g_saulKadaDesertEventScenes[];
extern MainDiscSegment g_saulKadaDesertVoiceClips[];
extern MainDiscSegment g_saulKadaDesertVoiceClipsHigh[];
extern AreaDoor *g_saulKadaDesertAreaDoors[];
extern AreaCamera g_saulKadaDesertAreaCameras[];
extern MapRenderSettings g_saulKadaDesertAreaDrawSettings[];
extern MapTileTextures g_saulKadaDesertMapTileTextures;
extern uint32_t g_saulKadaDesertFogLevels[];
extern BackgroundLayerSettings **g_saulKadaDesertBackgroundLayers[];
extern uint32_t *g_saulKadaDesertBackdrops[];
extern EntitySpawn *g_saulKadaDesertAreaEntities[];

void SetupSaulKadaDesert(void);
void EnterSaulKadaDesertArea(int mode);
void PrepareSaulKadaDesertArea(void);
void DrawMinimapSaulKadaIsland(void);

#endif
