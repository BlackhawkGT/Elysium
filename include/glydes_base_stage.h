#ifndef MML2_GLYDES_BASE_STAGE_H
#define MML2_GLYDES_BASE_STAGE_H

#include "stage_loading.h"
#include "state_tables.h"
#include "stage_tables.h"
#include "area_signal.h"
#include "main_disc.h"

extern ActorFunc *g_glydesBaseAActorTypes[];
extern ModelFunc *g_glydesBaseAModelTypes[];
extern SceneObjectFunc g_glydesBaseAObjectTypes[];
extern UnitFunc g_glydesBaseAUnitTypes[];
extern SmallEntityFunc g_glydesBaseASmallTypes[];
extern SpawnTrigger *g_glydesBaseASpawnTriggers[];
extern GroupSpawn *g_glydesBaseASpawnGroups[];
extern AreaSignal g_glydesBaseAAreaSignals[];
extern uint8_t g_glydesBaseACellZones[];
extern EventSceneStepFunc g_glydesBaseAEventScenes[];
extern MainDiscSegment g_glydesBaseAVoiceClips[];
extern MainDiscSegment g_glydesBaseAVoiceClipsHigh[];

extern ActorFunc *g_glydesBaseBActorTypes[];
extern ModelFunc *g_glydesBaseBModelTypes[];
extern SceneObjectFunc g_glydesBaseBObjectTypes[];
extern UnitFunc g_glydesBaseBUnitTypes[];
extern SmallEntityFunc g_glydesBaseBSmallTypes[];
extern SpawnTrigger *g_glydesBaseBSpawnTriggers[];
extern GroupSpawn *g_glydesBaseBSpawnGroups[];
extern AreaSignal g_glydesBaseBAreaSignals[];
extern EventSceneStepFunc g_glydesBaseBEventScenes[];
extern MainDiscSegment g_glydesBaseBVoiceClips[];
extern MainDiscSegment g_glydesBaseBVoiceClipsHigh[];

#endif
