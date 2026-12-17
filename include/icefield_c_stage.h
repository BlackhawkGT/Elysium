#ifndef MML2_ICEFIELD_C_STAGE_H
#define MML2_ICEFIELD_C_STAGE_H
#include "background_layer_data.h"
#include "callbacks.h"
#include "icefield_stage.h"
#include "stage_data.h"
#include "stage_tables.h"
#include "stage_palette_fades.h"
#include "area_signal.h"
#include "main_disc.h"
void PrepareIcefieldC_Area(void);
extern ActorFunc *g_icefieldCActorTypes[];
extern ModelFunc *g_icefieldCModelTypes[];
extern SceneObjectFunc g_icefieldCObjectTypes[];
extern UnitFunc g_icefieldCUnitTypes[];
extern SmallEntityFunc g_icefieldCSmallTypes[];
extern SpawnTrigger *g_icefieldCSpawnTriggers[];
extern GroupSpawn *g_icefieldCSpawnGroups[];
extern StageEncounters g_icefieldCEncounters;
extern AreaSignal g_icefieldCAreaSignals[];
extern StagePaletteFade g_icefieldCPaletteFades[];
extern EventSceneStepFunc g_icefieldCEventScenes[];
extern MainDiscSegment g_icefieldCVoiceClipsHigh[];
extern AreaCamera g_icefieldCAreaCameras[];
extern MapRenderSettings g_icefieldCAreaDrawSettings[];
extern MapTileTextures g_icefieldCMapTileTextures;
extern uint32_t g_icefieldCFogLevels[];
extern BackgroundLayerSettings **g_icefieldCBackgroundLayers[];
extern uint32_t *g_icefieldCOpeningBackdrops[];
extern uint32_t *g_icefieldCBackdrops[];
extern EntitySpawn *g_icefieldCAreaEntities[];
extern AreaDoor *g_icefieldCAreaDoors[];
extern AreaDoor g_icefieldCArea0Doors[3];
#define g_icefieldCArea0ExitArea (g_icefieldCArea0Doors[0].area)
extern uint32_t g_icefieldCEarlyAutoNavAreas[7];
extern uint32_t g_icefieldCLateAutoNavAreas[7];
extern AutoNavMarker g_icefieldCEarlyAutoNavExits[10];
extern AutoNavMarker g_icefieldCLateAutoNavExits[10];

#endif
