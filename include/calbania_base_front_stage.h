#ifndef MML2_CALBANIA_BASE_FRONT_STAGE_H
#define MML2_CALBANIA_BASE_FRONT_STAGE_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "entity_pool_updates.h"
#include "map_render_settings.h"
#include "stage_loading.h"
#include "stage_spawner_data.h"
#include "state_tables.h"
#include "entity_spawn.h"
#include "scalar_types.h"
#include "stage_tables.h"
#include "main_disc.h"

void PrepareCalbaniaBaseFrontArea(void);
extern ActorFunc *g_calbaniaBaseFrontActorTypes[];
extern ModelFunc *g_calbaniaBaseFrontModelTypes[];
extern SceneObjectFunc g_calbaniaBaseFrontObjectTypes[22];
extern UnitFunc g_calbaniaBaseFrontUnitTypes[8];
extern SmallEntityFunc g_calbaniaBaseFrontSmallTypes[11];
extern uint8_t g_calbaniaBaseFrontCellZones[32];
extern SpawnTrigger *g_calbaniaBaseFrontSpawnTriggers[];
extern GroupSpawn *g_calbaniaBaseFrontSpawnGroups[];
extern EventSceneStepFunc g_calbaniaBaseFrontEventScenes[];
extern MainDiscSegment g_calbaniaBaseFrontVoiceClips[];
extern MainDiscSegment g_calbaniaBaseFrontVoiceClipsHigh[];
extern AreaCamera g_calbaniaBaseFrontAreaCameras[];
extern MapRenderSettings g_calbaniaBaseFrontAreaDrawSettings[];
extern MapTileTextures g_calbaniaBaseFrontMapTileTextures;
extern uint32_t g_calbaniaBaseFrontAreaFogLevels[];
extern BackgroundLayerSettings **g_calbaniaBaseFrontBackgroundLayers[];
extern uint32_t *g_calbaniaBaseFrontBackdrops[];
extern EntitySpawn *g_calbaniaBaseFrontAreaEntities[];
extern AreaDoor *g_calbaniaBaseFrontAreaDoors[];
void CalbaniaBaseFrontSpawner_RunVariant(SmallEntity *self);

void SpawnFixedActorGroup(SmallEntity *self);
void SpawnTwoListedActors(SmallEntity *self);
void SpawnCountedListedActor(SmallEntity *self);
void SpawnSixListedActors(SmallEntity *self);
extern CountedSpawn g_calbaniaBaseFrontActorSpawns[3];
extern CountedSpawn g_calbaniaBaseFrontLaterActorSpawns[6];

#endif
