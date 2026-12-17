#ifndef MML2_KIMOTOMA_STAGE_LOADING_H
#define MML2_KIMOTOMA_STAGE_LOADING_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "callbacks.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "map_render_settings.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "stage_tables.h"
#include "walk_routes.h"
#include "main_disc.h"

extern ActorFunc *g_kimotomaAActorTypes[];
extern ModelFunc *g_kimotomaAModelTypes[];
extern SceneObjectFunc g_kimotomaAObjectTypes[16];
extern UnitFunc g_kimotomaAUnitTypes[16];
extern SmallEntityFunc g_kimotomaASmallTypes[];
extern SpawnTrigger *g_kimotomaASpawnTriggers[];
extern GroupSpawn *g_kimotomaASpawnGroups[];
extern WalkRoutePoint *g_kimotomaAWalkRoutes[];
extern EventSceneStepFunc g_kimotomaAEventScenes[];
extern MainDiscSegment g_kimotomaAVoiceClipsHigh[];
extern MainDiscSegment g_kimotomaBVoiceClipsHigh[];
extern MapTileTextures g_kimotomaAMapTileTextures;
extern uint32_t g_kimotomaAFogLevels[];
extern MapRenderSettings g_kimotomaAAreaDrawSettings[];
extern BackgroundLayerSettings **g_kimotomaABackgroundLayers[];
extern uint32_t *g_kimotomaABackdrops[];
extern EntitySpawn *g_kimotomaAAreaEntities[];
extern AreaCamera g_kimotomaAAreaCameras[];
extern AreaDoor *g_kimotomaAAreaDoors[];
extern StageAreaUpdate *g_kimotomaAAreaUpdates[];
extern EntitySpawn g_kimotomaACentralTownspeople[5];
extern MapTileTextures g_kimotomaBMapTileTextures;
extern uint32_t g_kimotomaBFogLevels[];
extern MapRenderSettings g_kimotomaBAreaDrawSettings[];
extern BackgroundLayerSettings **g_kimotomaBBackgroundLayers[];
extern uint32_t *g_kimotomaBBackdrops[];
extern EntitySpawn *g_kimotomaBAreaEntities[5];
extern AreaCamera g_kimotomaBAreaCameras[];
extern AreaDoor *g_kimotomaBAreaDoors[];

void PrepareKimotomaA_Area(void);
void UpdateKimotomaA_CentralArea_Story13To20(StageEventState *state);
void PrepareKimotomaArea(void);
void DrawMapSaulKadaIsland(void);

#endif
