#ifndef MML2_SULPHUR_BOTTOM_STAGE_H
#define MML2_SULPHUR_BOTTOM_STAGE_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "area_signal.h"
#include "callbacks.h"
#include "entity_spawn.h"
#include "entity_pool_updates.h"
#include "map_render_settings.h"
#include "stage_loading.h"
#include "stage_55.h"
#include "state_tables.h"
#include "stage_tables.h"
#include "walk_routes.h"

void DrawMapSulphurBottom(void);
void DrawMinimapSulphurBottom(void);
void PrepareSulphurBottomA_Area(void);
void PrepareSulphurBottomB_Area(void);
void PrepareSulphurBottomDockArea(void);

#define EVENT_SCENE_SULPHUR_BOTTOM_DECK_59 0x59

extern AreaDoor g_sulphurBottomBArea0Doors[];
extern AreaDoor g_sulphurBottomBArea0DoorToArea1;
extern AreaDoor g_sulphurBottomBArea0DoorToArea6;
extern AreaDoor g_sulphurBottomBArea0DoorToDeck;

/* The code that reads these is linked into several files, and each of them defines its own tables under these
   names. */
extern ActorFunc *g_sulphurBottomActorTypes[];
extern ActorFunc *g_sulphurBottomBSulphurBottomActorTypes[];
extern ModelFunc *g_sulphurBottomModelTypes[];
extern ModelFunc *g_sulphurBottomBSulphurBottomModelTypes[];
extern SpawnTrigger *g_sulphurBottomSpawnTriggers[];
extern SpawnTrigger *g_sulphurBottomBSulphurBottomSpawnTriggers[];
extern GroupSpawn *g_sulphurBottomSpawnGroups[];
extern GroupSpawn *g_sulphurBottomBSulphurBottomSpawnGroups[];
extern WalkRoutePoint *g_sulphurBottomWalkRoutes[];
extern WalkRoutePoint *g_sulphurBottomBSulphurBottomWalkRoutes[];

extern EventSceneStepFunc g_sulphurBottomAEventScenes[];
extern MapTileTextures g_sulphurBottomAMapTileTextures;
extern uint8_t g_sulphurBottomAFogLevels[];
extern AreaDoor *g_sulphurBottomAAreaDoors[];
extern AreaCamera g_sulphurBottomAAreaCameras[];
extern MapRenderSettings g_sulphurBottomAAreaDrawSettings[];
extern BackgroundLayerSettings **g_sulphurBottomABackgroundLayers[];
extern uint32_t *g_sulphurBottomABackdrops[];
extern EntitySpawn *g_sulphurBottomAAreaEntities[];
extern StageAreaUpdate *g_sulphurBottomAAreaUpdates[];
extern SceneObjectFunc g_sulphurBottomAObjectTypes[];
extern UnitFunc g_sulphurBottomAUnitTypes[];
extern SmallEntityFunc g_sulphurBottomASmallTypes[];

extern MapTileTextures g_sulphurBottomBMapTileTextures;
extern uint8_t g_sulphurBottomBFogLevels[];
extern AreaDoor *g_sulphurBottomBAreaDoors[];
extern AreaCamera g_sulphurBottomBAreaCameras[];
extern MapRenderSettings g_sulphurBottomBAreaDrawSettings[];
extern BackgroundLayerSettings **g_sulphurBottomBBackgroundLayers[];
extern uint32_t *g_sulphurBottomBBackdrops[];
extern EntitySpawn *g_sulphurBottomBAreaEntities[];
extern StageAreaUpdate g_sulphurBottomBAreaUpdates[];

extern ActorFunc *g_sulphurBottomDockActorTypes[];
extern ModelFunc *g_sulphurBottomDockModelTypes[];
extern SpawnTrigger *g_sulphurBottomDockSpawnTriggers[];
extern GroupSpawn *g_sulphurBottomDockSpawnGroups[];
extern WalkRoutePoint *g_sulphurBottomDockWalkRoutes[];
extern EventSceneStepFunc g_sulphurBottomDockEventScenes[];
extern MapTileTextures g_sulphurBottomDockMapTileTextures;
extern uint8_t g_sulphurBottomDockFogLevels[];
extern AreaDoor *g_sulphurBottomDockAreaDoors[];
extern AreaCamera g_sulphurBottomDockAreaCameras[];
extern MapRenderSettings g_sulphurBottomDockAreaDrawSettings[];
extern BackgroundLayerSettings **g_sulphurBottomDockBackgroundLayers[];
extern uint32_t *g_sulphurBottomDockBackdrops[];
extern EntitySpawn *g_sulphurBottomDockAreaEntities[];
extern StageAreaUpdate *g_sulphurBottomDockAreaUpdates[];
extern SceneObjectFunc g_sulphurBottomDockObjectTypes[];
extern UnitFunc g_sulphurBottomDockUnitTypes[];
extern SmallEntityFunc g_sulphurBottomDockSmallTypes[];

extern ActorFunc *g_sulphurBottomDeckActorTypes[];
extern ModelFunc *g_sulphurBottomDeckModelTypes[];
extern SpawnTrigger *g_sulphurBottomDeckSpawnTriggers[];
extern GroupSpawn *g_sulphurBottomDeckSpawnGroups[];
extern StagePaletteFade g_sulphurBottomDeckPaletteFades[];
extern EventSceneStepFunc g_sulphurBottomDeckEventScenes[];
extern MapTileTextures g_sulphurBottomDeckMapTileTextures;
extern uint8_t g_sulphurBottomDeckFogLevels[];
extern AreaDoor *g_sulphurBottomDeckAreaDoors[];
extern AreaCamera g_sulphurBottomDeckAreaCameras[];
extern MapRenderSettings g_sulphurBottomDeckAreaDrawSettings[];
extern BackgroundLayerSettings **g_sulphurBottomDeckBackgroundLayers[];
extern uint32_t *g_sulphurBottomDeckBackdrops[];
extern EntitySpawn *g_sulphurBottomDeckAreaEntities[6];
extern StageAreaUpdate g_sulphurBottomDeckAreaUpdates[];
extern SceneObjectFunc g_sulphurBottomDeckObjectTypes[];
extern UnitFunc g_sulphurBottomDeckUnitTypes[];
extern SmallEntityFunc g_sulphurBottomDeckSmallTypes[];

extern ActorFunc *g_tutorialActorTypes[];
extern SpawnTrigger *g_tutorialSpawnTriggers[];
extern GroupSpawn *g_tutorialSpawnGroups[];
extern EventSceneStepFunc g_tutorialEventScenes[];
extern MapTileTextures g_tutorialMapTileTextures;
extern uint8_t g_tutorialFogLevels[];
extern AreaDoor *g_tutorialAreaDoors[];
extern AreaCamera g_tutorialAreaCameras[];
extern MapRenderSettings g_tutorialAreaDrawSettings[];
extern BackgroundLayerSettings **g_tutorialBackgroundLayers[];
extern uint32_t *g_tutorialBackdrops[];
extern EntitySpawn *g_tutorialAreaEntities[];
extern StageAreaUpdate g_tutorialAreaUpdates[];
extern SceneObjectFunc g_tutorialObjectTypes[];
extern UnitFunc g_tutorialUnitTypes[];
extern SmallEntityFunc g_tutorialSmallTypes[];

extern ModelFunc *g_tutorialModelTypes[];
extern AreaSignal g_tutorialAreaSignals[];

extern EntitySpawn g_sulphurBottomAArea2Actor[1];
extern EntitySpawn g_sulphurBottomAArea3Story2To4Actor[1];
extern EntitySpawn g_sulphurBottomAArea3Story5To10Actor[1];
extern EntitySpawn g_sulphurBottomBArea3Actor[1];
extern EntitySpawn g_sulphurBottomBArea4Actor[1];
extern EntitySpawn g_sulphurBottomBArea5Story2To4Actor[1];
extern EntitySpawn g_sulphurBottomBArea5Story5To10Actor[1];
/* Several stages define their own table under each of these names, for the area update code they share. */
extern EntitySpawn g_stageAreaSpawn[1];
extern EntitySpawn g_yosyonkeDStageAreaSpawn[1];
extern EntitySpawn g_yosyonkeCStageAreaSpawn[1];
extern EntitySpawn g_sulphurBottomAStageAreaSpawn[1];
extern EntitySpawn g_poktePlainsStageAreaSpawn[1];
extern EntitySpawn g_calincaTundraAStageAreaSpawn[1];
extern EntitySpawn g_stageAreaActors[3];
extern EntitySpawn g_saulKadaDesertStageAreaActors[3];
extern EntitySpawn g_stageAreaFirstSpawn[1];
extern EntitySpawn g_yosyonkeDStageAreaFirstSpawn[1];
extern EntitySpawn g_sulphurBottomDockStageAreaFirstSpawn[1];
extern EntitySpawn g_stageAreaSecondSpawn[1];
extern EntitySpawn g_sulphurBottomDockStageAreaSecondSpawn[1];
extern EntitySpawn g_stageAreaSecondSpawns[3];
extern EntitySpawn g_yosyonkeDStageAreaSecondSpawns[3];

extern EntitySpawn g_sulphurBottomDockJunkShopStory5To10Actor[1];
extern EntitySpawn g_sulphurBottomDockJunkShopStory11To13Actor[1];
extern EntitySpawn g_sulphurBottomDockJunkShopStory17To18Actors[3];

#endif
