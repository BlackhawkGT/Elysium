#ifndef MML2_KIMOTOMA_E_STAGE_H
#define MML2_KIMOTOMA_E_STAGE_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "entity_pool_updates.h"
#include "map_render_settings.h"
#include "state_tables.h"
#include "entity_spawn.h"
#include "stage_tables.h"
#include "walk_routes.h"
#include "main_disc.h"

typedef struct KimotomaECellSpawnerData {
    uint8_t modelSpawned;
    uint8_t _01[7];
} KimotomaECellSpawnerData;

#define KIMOTOMA_E_CELL_SPAWNER_DATA(e) ((KimotomaECellSpawnerData *)&(e)->data)

extern ActorFunc *g_kimotomaEActorTypes[];
extern ModelFunc *g_kimotomaEModelTypes[];
extern SceneObjectFunc g_kimotomaEObjectTypes[];
extern UnitFunc g_kimotomaEUnitTypes[];
extern SmallEntityFunc g_kimotomaESmallTypes[];
extern SpawnTrigger *g_kimotomaESpawnTriggers[];
extern GroupSpawn *g_kimotomaESpawnGroups[];
extern WalkRoutePoint *g_kimotomaEWalkRoutes[];
extern EventSceneStepFunc g_kimotomaEEventScenes[];
extern MainDiscSegment g_kimotomaEVoiceClips[];
extern MainDiscSegment g_kimotomaEVoiceClipsHigh[];
extern AreaDoor *g_kimotomaEAreaDoors[];
extern AreaCamera g_kimotomaEAreaCameras[];
extern MapRenderSettings g_kimotomaEAreaDrawSettings[];
extern MapTileTextures g_kimotomaEMapTileTextures;
extern uint32_t g_kimotomaEFogLevels[];
extern BackgroundLayerSettings **g_kimotomaEBackgroundLayers[];
extern uint32_t *g_kimotomaEBackdrops[];
extern EntitySpawn *g_kimotomaEAreaEntities[];

void KimotomaE_MarkCellsForSetFlags(void);
void SetMapCellType9IfEmpty(short posX, short z);
void SetKimotomaEMapPieces(void);
void KimotomaE_SpawnGlowWallAt(int16_t *position, unsigned value);

#endif
