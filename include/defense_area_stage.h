#ifndef MML2_DEFENSE_AREA_STAGE_H
#define MML2_DEFENSE_AREA_STAGE_H

#include "state_tables.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "area_signal.h"
#include "main_disc.h"

extern ActorFunc *g_defenseAreaAActorTypes[];
extern ModelFunc *g_defenseAreaAModelTypes[];
extern SceneObjectFunc g_defenseAreaAObjectTypes[];
extern UnitFunc g_defenseAreaAUnitTypes[];
extern SmallEntityFunc g_defenseAreaASmallTypes[];
extern SpawnTrigger *g_defenseAreaASpawnTriggers[];
extern GroupSpawn *g_defenseAreaASpawnGroups[];
extern StagePaletteFade g_defenseAreaAPaletteFades[];
extern EventSceneStepFunc g_defenseAreaAEventScenes[];
extern MainDiscSegment g_defenseAreaAVoiceClips[];
extern MainDiscSegment g_defenseAreaAVoiceClipsHigh[];

extern ActorFunc *g_defenseAreaBActorTypes[];
extern ModelFunc *g_defenseAreaBModelTypes[];
extern SceneObjectFunc g_defenseAreaBObjectTypes[];
extern UnitFunc g_defenseAreaBUnitTypes[];
extern SmallEntityFunc g_defenseAreaBSmallTypes[];
extern SpawnTrigger *g_defenseAreaBSpawnTriggers[];
extern GroupSpawn *g_defenseAreaBSpawnGroups[];
extern AreaSignal g_defenseAreaBAreaSignals[];
extern StagePaletteFade g_defenseAreaBPaletteFades[];
extern EventSceneStepFunc g_defenseAreaBEventScenes[];
extern MainDiscSegment g_defenseAreaBVoiceClips[];
extern MainDiscSegment g_defenseAreaBVoiceClipsHigh[];

void DrawMapDefenseArea(void);
void PrepareDefenseArea_Area(void);
void PrepareDefenseAreaB_Area(void);

#endif
