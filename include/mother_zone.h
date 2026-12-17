#ifndef MML2_MOTHER_ZONE_H
#define MML2_MOTHER_ZONE_H

#include "state_tables.h"
#include "scene_event_runners.h"
#include "save_data.h"
#include "trigger_spawner.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "area_signal.h"
#include "main_disc.h"
#include "callbacks.h"

/* Both versions use this fixed buffer when saving on the way out of area 3. */
#define MOTHER_ZONE_SAVE_BUFFER ((SaveData *)FILE_MEMORY(0x8010fc00))

extern ActorFunc *g_motherZoneAActorTypes[];
extern ModelFunc *g_motherZoneAModelTypes[];
extern SceneObjectFunc g_motherZoneAObjectTypes[];
extern UnitFunc g_motherZoneAUnitTypes[];
extern SmallEntityFunc g_motherZoneASmallTypes[];
extern SpawnTrigger *g_motherZoneASpawnTriggers[];
extern GroupSpawn *g_motherZoneASpawnGroups[];
extern StagePaletteFade g_motherZoneAPaletteFades[];
extern EventSceneStepFunc g_motherZoneAEventScenes[];
extern MainDiscSegment g_motherZoneAVoiceClips[];
extern MainDiscSegment g_motherZoneAVoiceClipsHigh[];

extern ActorFunc *g_motherZoneBActorTypes[];
extern ModelFunc *g_motherZoneBModelTypes[];
extern SceneObjectFunc g_motherZoneObjectTypes[];
extern SceneObjectFunc g_motherZoneCMotherZoneObjectTypes[];
extern UnitFunc g_motherZoneUnitTypes[];
extern UnitFunc g_motherZoneCMotherZoneUnitTypes[];
extern SmallEntityFunc g_motherZoneSmallTypes[];
extern SmallEntityFunc g_motherZoneCMotherZoneSmallTypes[];
extern SpawnTrigger *g_motherZoneBSpawnTriggers[];
extern GroupSpawn *g_motherZoneBSpawnGroups[];
extern StagePaletteFade g_motherZoneBPaletteFades[];
extern EventSceneStepFunc g_motherZoneBEventScenes[];
extern MainDiscSegment g_motherZoneVoiceClips[];
extern MainDiscSegment g_motherZoneCMotherZoneVoiceClips[];
extern MainDiscSegment g_motherZoneVoiceClipsHigh[];
extern MainDiscSegment g_motherZoneCMotherZoneVoiceClipsHigh[];
extern StageAreaUpdate g_motherZoneBAreaUpdates[];

extern ActorFunc *g_motherZoneDActorTypes[];
extern ModelFunc *g_motherZoneDModelTypes[];
extern SceneObjectFunc g_motherZoneDObjectTypes[];
extern UnitFunc g_motherZoneDUnitTypes[];
extern Handler g_motherZoneDSmallTypes[];
extern SpawnTrigger *g_motherZoneDSpawnTriggers[];
extern GroupSpawn *g_motherZoneDSpawnGroups[];
extern StagePaletteFade g_motherZoneDPaletteFades[];
extern EventSceneStepFunc g_motherZoneDEventScenes[];
extern MainDiscSegment g_motherZoneDVoiceClips[];
extern MainDiscSegment g_motherZoneDVoiceClipsHigh[];

extern ActorFunc *g_motherZoneEActorTypes[];
extern ModelFunc *g_motherZoneEModelTypes[];
extern SceneObjectFunc g_motherZoneEObjectTypes[];
extern UnitFunc g_motherZoneEUnitTypes[];
extern SmallEntityFunc g_motherZoneESmallTypes[];
extern SpawnTrigger *g_motherZoneESpawnTriggers[];
extern GroupSpawn *g_motherZoneESpawnGroups[];
extern AreaSignal g_motherZoneEAreaSignals[];
extern StagePaletteFade g_motherZoneEPaletteFades[];
extern EventSceneStepFunc g_motherZoneEEventScenes[];

void DrawMapMotherZone(void);
void PrepareMotherZoneB_Area(void);

#endif
