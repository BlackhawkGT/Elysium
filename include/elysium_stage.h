#ifndef MML2_ELYSIUM_STAGE_H
#define MML2_ELYSIUM_STAGE_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "callbacks.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "stage_loading.h"
#include "stage_tables.h"
#include "area_signal.h"
#include "main_disc.h"

extern ActorFunc *g_elysiumActorTypes[];
extern ModelFunc *g_elysiumModelTypes[];
extern SceneObjectFunc g_elysiumObjectTypes[];
extern UnitFunc g_elysiumUnitTypes[];
extern SmallEntityFunc g_elysiumSmallTypes[];
extern SpawnTrigger *g_elysiumSpawnTriggers[];
extern GroupSpawn *g_elysiumSpawnGroups[];
extern AreaSignal g_elysiumAreaSignals[];
extern StagePaletteFade g_elysiumPaletteFades[];
extern uint8_t g_elysiumCellZones[];
extern EventSceneStepFunc g_elysiumEventScenes[];
extern MainDiscSegment g_elysiumVoiceClips[];
extern MainDiscSegment g_elysiumVoiceClipsHigh[];
extern AreaDoor *g_elysiumAreaDoors[];
extern AreaCamera g_elysiumAreaCameras[];
extern MapRenderSettings g_elysiumAreaDrawSettings[];
extern MapTileTextures g_elysiumMapTileTextures;
extern uint32_t g_elysiumFogLevels[];
extern uint32_t g_elysiumArea1FogLevels[];
extern BackgroundLayerSettings **g_elysiumBackgroundLayers[];
extern uint32_t *g_elysiumBackdrops[];
extern EntitySpawn *g_elysiumAreaEntities[14];
extern StageAreaUpdate g_elysiumAreaScripts[];
extern EntitySpawn g_elysiumArea5Horokkos[2];
extern EntitySpawn g_elysiumArea7Horokkos[3];

void PrepareElysiumArea(void);

#endif
