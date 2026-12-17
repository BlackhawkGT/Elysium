#ifndef MML2_STAGE_02_H
#define MML2_STAGE_02_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "callbacks.h"
#include "state_tables.h"
#include "main_disc.h"
#include "scene_event_runners.h"
#include "stage_loading.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"

#define EVENT_SCENE_STAGE02 0x3

extern ActorFunc *g_stage02ActorTypes[];
extern ModelFunc *g_stage02ModelTypes[];
extern SceneObjectFunc g_stage02ObjectTypes[];
extern UnitFunc g_stage02UnitTypes[];
extern SmallEntityFunc g_stage02SmallTypes[];
extern SpawnTrigger *g_stage02SpawnTriggers[];
extern GroupSpawn *g_stage02SpawnGroups[];
extern StagePaletteFade g_stage02PaletteFades[];
extern EventSceneStepFunc g_stage02EventScenes[];
extern MainDiscSegment g_stage02VoiceClips[];
extern MainDiscSegment g_stage02VoiceClipsHigh[];
extern MapTileTextures g_stage02MapTileTextures;
extern uint32_t g_stage02FogLevels[];
extern MapRenderSettings g_stage02AreaDrawSettings[];
extern BackgroundLayerSettings **g_stage02BackgroundLayers[];
extern uint32_t *g_stage02Backdrops[];
extern EntitySpawn *g_stage02AreaEntities[];
extern AreaCamera g_stage02AreaCameras[];
extern StageAreaUpdate g_stage02AreaUpdates[];

#endif
