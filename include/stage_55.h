#ifndef MML2_STAGE_55_H
#define MML2_STAGE_55_H

#include "state_tables.h"
#include "trigger_spawner.h"
#include "stage_tables.h"
#include "area_signal.h"

extern ActorFunc *g_stage55ActorTypes[];
extern ModelFunc *g_stage55ModelTypes[];
extern SceneObjectFunc g_stage55ObjectTypes[];
extern UnitFunc g_stage55UnitTypes[];
extern SmallEntityFunc g_stage55SmallTypes[];
extern SpawnTrigger *g_stage55SpawnTriggers[];
extern GroupSpawn *g_stage55SpawnGroups[];
extern AreaSignal g_stage55AreaSignals[];
extern EventSceneStepFunc g_stage55EventScenes[];

void DrawMapCommon(void);

#endif
