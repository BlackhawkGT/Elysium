#ifndef MML2_STAGE_59_H
#define MML2_STAGE_59_H

#include "scalar_types.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"

extern ActorFunc *g_stage59ActorTypes[];
extern UnitFunc g_stage59UnitTypes[];
extern SmallEntityFunc g_stage59SmallTypes[];
extern SpawnTrigger *g_stage59SpawnTriggers[];
extern GroupSpawn *g_stage59SpawnGroups[];
extern EventSceneStepFunc g_stage5AEventScenes[];
/* Stages 59 and 5A each define their own table under each of these names. */
extern ModelFunc *g_stageModelTypes[];
extern ModelFunc *g_stage5AStageModelTypes[];
extern StagePaletteFade g_stagePaletteFadeList[];
extern StagePaletteFade g_stage5AStagePaletteFadeList[];

void DrawMinimapStage59To5B(void);
void PrepareStages59To5BArea(void);

#endif
