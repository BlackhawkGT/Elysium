#ifndef MML2_YOSYONKE_D_H
#define MML2_YOSYONKE_D_H

#include "auto_nav.h"
#include "state_tables.h"
#include "trigger_spawner.h"

extern ActorFunc *g_yosyonkeDActorTypes[];
extern ModelFunc *g_yosyonkeDModelTypes[];
extern SceneObjectFunc g_yosyonkeDObjectTypes[];
extern UnitFunc g_yosyonkeDUnitTypes[];
extern SmallEntityFunc g_yosyonkeDSmallTypes[];
extern SpawnTrigger *g_yosyonkeDSpawnTriggers[];
extern GroupSpawn *g_yosyonkeDSpawnGroups[];
extern EventSceneStepFunc g_yosyonkeDEventScenes[];
extern uint32_t g_yosyonkeDAutoNavAreas[24];
extern AutoNavMarker g_yosyonkeDAutoNavExits[46];

#endif
