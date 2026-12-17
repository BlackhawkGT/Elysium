#ifndef MML2_DEFENSE_PLATFORM_AB_LOADING_H
#define MML2_DEFENSE_PLATFORM_AB_LOADING_H

#include "area_camera.h"
#include "area_door.h"
#include "entity_pool_updates.h"
#include "map_render_settings.h"
#include "nino_stage_loading.h"
#include "state_tables.h"
#include "stage_tables.h"
#include "walk_routes.h"
#include "area_signal.h"
#include "main_disc.h"

extern ActorFunc *g_defensePlatformAActorTypes[];
extern ModelFunc *g_defensePlatformAModelTypes[];
extern SceneObjectFunc g_defensePlatformAObjectTypes[];
extern UnitFunc g_defensePlatformAUnitTypes[];
extern SmallEntityFunc g_defensePlatformASmallTypes[];
extern SpawnTrigger *g_defensePlatformASpawnTriggers[];
extern GroupSpawn *g_defensePlatformASpawnGroups[];
extern AreaSignal g_defensePlatformAAreaSignals[];
extern WalkRoutePoint *g_defensePlatformAWalkRoutes[];
extern EventSceneStepFunc g_defensePlatformAEventScenes[];
extern MainDiscSegment g_defensePlatformAVoiceClips[];
extern MainDiscSegment g_defensePlatformAVoiceClipsHigh[];
extern AreaDoor *g_defensePlatformAAreaDoors[];
extern AreaCamera g_defensePlatformAAreaCameras[];
extern MapRenderSettings g_defensePlatformAAreaDrawSettings[];
extern MapTileTextures g_defensePlatformAMapTileTextures;
extern uint32_t g_defensePlatformAAreaFogLevels[];
extern uint32_t *g_defensePlatformABackdrops[];
extern EntitySpawn *g_defensePlatformAAreaEntities[];
void PrepareDefensePlatformA_Area(void);

extern ActorFunc *g_defensePlatformBActorTypes[];
extern ModelFunc *g_defensePlatformBModelTypes[];
extern SceneObjectFunc g_defensePlatformBObjectTypes[];
extern UnitFunc g_defensePlatformBUnitTypes[];
extern SmallEntityFunc g_defensePlatformBSmallTypes[];
extern SpawnTrigger *g_defensePlatformBSpawnTriggers[];
extern GroupSpawn *g_defensePlatformBSpawnGroups[];
extern AreaSignal g_defensePlatformBAreaSignals[];
extern WalkRoutePoint *g_defensePlatformBWalkRoutes[];
extern EventSceneStepFunc g_defensePlatformBEventScenes[];
extern MainDiscSegment g_defensePlatformBVoiceClips[];
extern MainDiscSegment g_defensePlatformBVoiceClipsHigh[];
extern AreaDoor *g_defensePlatformBAreaDoors[];
extern AreaCamera g_defensePlatformBAreaCameras[];
extern MapRenderSettings g_defensePlatformBAreaDrawSettings[];
extern MapTileTextures g_defensePlatformBMapTileTextures;
extern uint32_t g_defensePlatformBAreaFogLevels[];
extern uint32_t *g_defensePlatformBBackdrops[];
extern EntitySpawn *g_defensePlatformBAreaEntities[];
void PrepareDefensePlatformB_Area(void);

extern SmallEntityFunc g_defensePlatformASpawnerStates[];
extern SmallEntityFunc g_defensePlatformASpawnerVariants[];
extern SmallEntityFunc g_defensePlatformASpawnerVariant1Steps[];
extern SmallEntityFunc g_defensePlatformBSpawnerStates[];
extern SmallEntityFunc g_defensePlatformBSpawnerVariants[];

extern Handler g_defensePlatformBSpawnerVariant1Steps[3];
void DefensePlatformBSpawner_WaitForThreeBirdbotsGone(SmallEntity *self, void *data);

struct SpawnSpot;
uint32_t SpawnZimmermanFromStageFlag(SmallEntity *spawner, struct SpawnSpot *place, struct SpawnSpot *target,
                                     uint8_t *spawn);
void WakeListedActor(uint8_t *actorList, int index);

typedef struct DefensePlatformWave {
    uint8_t spotIndices[4];
    int16_t waitFrames;
    uint16_t unused;
} DefensePlatformWave;

extern DefensePlatformWave g_defensePlatformAGlydeWaves[5];

void SetListedActorVariantUnlessFlag(uint8_t *actorList, uint8_t *listing, uint8_t value);

#endif
