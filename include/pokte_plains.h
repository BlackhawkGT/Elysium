#ifndef MML2_POKTE_PLAINS_H
#define MML2_POKTE_PLAINS_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "scalar_types.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "walk_routes.h"

extern ActorFunc *g_poktePlainsActorTypes[];
extern ModelFunc *g_poktePlainsModelTypes[];
extern SceneObjectFunc g_poktePlainsObjectTypes[];
extern UnitFunc g_poktePlainsUnitTypes[];
extern SmallEntityFunc g_poktePlainsSmallTypes[];
extern SpawnTrigger *g_poktePlainsSpawnTriggers[];
extern GroupSpawn *g_poktePlainsSpawnGroups[];
extern WalkRoutePoint *g_poktePlainsWalkRoutes[];
extern EventSceneStepFunc g_poktePlainsEventScenes[];
extern MainDiscSegment g_poktePlainsVoiceClips[];
extern MainDiscSegment g_poktePlainsVoiceClipsHigh[];
extern MapTileTextures g_poktePlainsMapTileTextures;
extern uint32_t g_poktePlainsAreaFogLevels[][32];
extern MapRenderSettings g_poktePlainsAreaDrawSettings[];
extern BackgroundLayerSettings **g_poktePlainsBackgroundLayers[];
extern uint32_t *g_poktePlainsBackdrops[];
extern EntitySpawn *g_poktePlainsAreaEntities[];
extern AreaCamera g_poktePlainsAreaCameras[];
extern AreaDoor *g_poktePlainsAreaDoors[];
extern AreaDoor g_poktePlainsArea0Doors[];
extern AreaDoor g_poktePlainsArea2Doors[];

#define g_poktePlainsVillageDoorArea (g_poktePlainsArea0Doors[0].area)
#define g_poktePlainsRuinsDoorStage (g_poktePlainsArea2Doors[0].stage)
#define g_poktePlainsRuinsDoorArea (g_poktePlainsArea2Doors[0].area)

#define g_poktePlainsServbot (g_poktePlainsArea0Entities[6])
#define g_poktePlainsVillagers (g_poktePlainsArea0Entities[7])

void PreparePoktePlainsArea(void);

#endif
