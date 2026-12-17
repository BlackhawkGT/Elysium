#ifndef MML2_KIMOTOMA_C_H
#define MML2_KIMOTOMA_C_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"
#include "entity_pool_updates.h"
#include "stage_loading.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "main_disc.h"

extern ActorFunc *g_kimotomaCActorTypes[];
extern ModelFunc *g_kimotomaCModelTypes[];
extern SceneObjectFunc g_kimotomaCObjectTypes[];
extern UnitFunc g_kimotomaCUnitTypes[];
extern SmallEntityFunc g_kimotomaCSmallTypes[];
extern SpawnTrigger *g_kimotomaCSpawnTriggers[];
extern GroupSpawn *g_kimotomaCSpawnGroups[];
extern EventSceneStepFunc g_kimotomaCEventScenes[];
extern MainDiscSegment g_kimotomaCVoiceClipsHigh[];
extern AreaDoor *g_kimotomaCAreaDoors[];
extern AreaCamera g_kimotomaCAreaCameras[];
extern MapRenderSettings g_kimotomaCAreaDrawSettings[];
extern MapTileTextures g_kimotomaCMapTileTextures;
extern uint32_t g_kimotomaCFogLevels[];
extern BackgroundLayerSettings **g_kimotomaCBackgroundLayers[];
extern uint32_t *g_kimotomaCBackdrops[];
extern EntitySpawn *g_kimotomaCAreaEntities[];

#endif
