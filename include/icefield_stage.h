#ifndef MML2_ICEFIELD_STAGE_H
#define MML2_ICEFIELD_STAGE_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "stage_loading.h"
#include "stage_tables.h"
#include "auto_nav.h"
#include "area_signal.h"
#include "callbacks.h"
#include "main_disc.h"

#define AUDIO_MODE_EXTRA_EFFECT_VOICE 0x80

void DrawMapForbiddenIsland(void);
void DrawMinimapForbiddenIsland(void);
extern ActorFunc *g_icefieldAActorTypes[];
extern ModelFunc *g_icefieldAModelTypes[];
extern SceneObjectFunc g_icefieldAObjectTypes[];
extern UnitFunc g_icefieldAUnitTypes[];
extern SmallEntityFunc g_icefieldASmallTypes[];
extern SpawnTrigger *g_icefieldASpawnTriggers[];
extern StageEncounters g_icefieldAEncounters;
extern AreaSignal g_icefieldAAreaSignals[];
extern EventSceneStepFunc g_icefieldAEventScenes[];
extern MainDiscSegment g_icefieldAVoiceClipsHigh[];
extern AreaDoor *g_icefieldAAreaDoors[];
extern AreaCamera g_icefieldAAreaCameras[];
extern MapRenderSettings g_icefieldAAreaDrawSettings[];
extern MapTileTextures g_icefieldAMapTileTextures;
extern uint32_t g_icefieldAFogLevels[];
extern BackgroundLayerSettings **g_icefieldABackgroundLayers[];
extern uint32_t *g_icefieldAOpeningBackdrops[];
extern uint32_t *g_icefieldABackdrops[];
extern EntitySpawn *g_icefieldAAreaEntities[2];
void PrepareIcefieldA_Area(void);

extern ActorFunc *g_icefieldBActorTypes[];
extern ModelFunc *g_icefieldBModelTypes[];
extern SceneObjectFunc g_icefieldBObjectTypes[];
extern UnitFunc g_icefieldBUnitTypes[];
extern SmallEntityFunc g_icefieldBSmallTypes[];
extern SpawnTrigger *g_icefieldBSpawnTriggers[];
extern StageEncounters g_icefieldBEncounters;
extern AreaSignal g_icefieldBAreaSignals[];
extern EventSceneStepFunc g_icefieldBEventScenes[];
extern MainDiscSegment g_icefieldBVoiceClipsHigh[];
extern AreaDoor *g_icefieldBAreaDoors[];
extern AreaCamera g_icefieldBAreaCameras[];
extern MapRenderSettings g_icefieldBAreaDrawSettings[];
extern uint32_t g_icefieldBFogLevels[];
extern BackgroundLayerSettings **g_icefieldBBackgroundLayers[];
extern uint32_t *g_icefieldBOpeningBackdrops[];
extern SceneStateCallback *g_icefieldBAreaUpdates[];
extern uint32_t *g_icefieldBBackdrops[];
extern EntitySpawn *g_icefieldBAreaEntities[];
void PrepareIcefieldB_Area(void);

extern GroupSpawn *g_icefieldASpawnGroups[];
extern GroupSpawn *g_icefieldBSpawnGroups[];
extern uint8_t g_icefieldACellZones[];
extern MainDiscSegment g_icefieldBVoiceClips[];
extern uint32_t g_icefieldBEarlyAutoNavAreas[];
extern uint32_t g_icefieldBLateAutoNavAreas[];
extern AutoNavMarker g_icefieldBEarlyAutoNavExits[];
extern AutoNavMarker g_icefieldBLateAutoNavExits[];

extern EntitySpawn g_icefieldBArea0MessageTrigger[1];

#endif
