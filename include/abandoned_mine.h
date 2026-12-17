#ifndef MML2_ABANDONED_MINE_H
#define MML2_ABANDONED_MINE_H

#include "entity_pool_updates.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "area_signal.h"

extern ActorFunc *g_abandonedMineActorTypes[];
extern ModelFunc *g_abandonedMineModelTypes[];
extern SceneObjectFunc g_abandonedMineObjectTypes[];
extern UnitFunc g_abandonedMineUnitTypes[];
extern SmallEntityFunc g_abandonedMineSmallTypes[];
extern SpawnTrigger *g_abandonedMineSpawnTriggers[];
extern GroupSpawn *g_abandonedMineSpawnGroups[];
extern AreaSignal g_abandonedMineAreaSignals[];
extern StagePaletteFade g_abandonedMinePaletteFades[];
extern EventSceneStepFunc g_abandonedMineEventScenes[];

void DrawMapAbandonedMine(void);
void DrawMinimapAbandonedMine(void);

#endif
