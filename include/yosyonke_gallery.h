#ifndef MML2_YOSYONKE_GALLERY_H
#define MML2_YOSYONKE_GALLERY_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "auto_nav.h"
#include "callbacks.h"
#include "entity_pool_updates.h"
#include "main_disc.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "stage_tables.h"
#include "state_tables.h"

extern StageAreaUpdate *g_yosyonkeGalleryAreaUpdates[];
extern EntitySpawn g_yosyonkeGalleryArea0Actors[2];
extern ActorFunc *g_yosyonkeGalleryActorTypes[];
extern ModelFunc *g_yosyonkeGalleryModelTypes[];
extern SceneObjectFunc g_yosyonkeGalleryObjectTypes[];
extern UnitFunc g_yosyonkeGalleryUnitTypes[32];
extern SmallEntityFunc g_yosyonkeGallerySmallTypes[];
extern SpawnTrigger *g_yosyonkeGallerySpawnTriggers[];
extern GroupSpawn *g_yosyonkeGallerySpawnGroups[];
extern EventSceneStepFunc g_yosyonkeGalleryEventScenes[];
extern MainDiscSegment g_yosyonkeGalleryVoiceClips[];
extern MainDiscSegment g_yosyonkeGalleryVoiceClipsHigh[];
extern AreaDoor *g_yosyonkeGalleryAreaDoors[];
extern AreaCamera g_yosyonkeGalleryAreaCameras[];
extern MapRenderSettings g_yosyonkeGalleryAreaDrawSettings[];
extern MapTileTextures g_yosyonkeGalleryMapTileTextures;
extern uint32_t g_yosyonkeGalleryAreaFogLevels[64];
extern BackgroundLayerSettings **g_yosyonkeGalleryBackgroundLayers[];
extern uint32_t *g_yosyonkeGalleryBackdrops[2];
extern EntitySpawn *g_yosyonkeGalleryAreaEntities[2];
extern uint32_t g_yosyonkeGalleryAutoNavAreas[24];
extern AutoNavMarker g_yosyonkeGalleryAutoNavExits[46];

void UpdateYosyonkeGalleryStory(StageEventState *eventState);
void FlashYosyonkeGalleryScreen(void);
void PrepareYosyonkeGalleryArea(void);

#endif
