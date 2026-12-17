#ifndef MML2_YOSYONKE_C_H
#define MML2_YOSYONKE_C_H

#include "entity_spawn.h"
#include "state_tables.h"
#include "trigger_spawner.h"

extern ActorFunc *g_yosyonkeCActorTypes[];
extern ModelFunc *g_yosyonkeCModelTypes[];
extern SceneObjectFunc g_yosyonkeCObjectTypes[];
extern UnitFunc g_yosyonkeCUnitTypes[];
extern SmallEntityFunc g_yosyonkeCSmallTypes[];
extern SpawnTrigger *g_yosyonkeCSpawnTriggers[];
extern GroupSpawn *g_yosyonkeCSpawnGroups[];
extern EventSceneStepFunc g_yosyonkeCEventScenes[];
extern EntitySpawn g_yosyonkeCArea1Actors[2];
extern EntitySpawn g_yosyonkeCArea1Units[3];
extern EntitySpawn g_yosyonkeCArea2Actors[2];
extern EntitySpawn g_yosyonkeCArea2Units[3];

#endif
