#ifndef MML2_POKTE_MAYORS_HOME_H
#define MML2_POKTE_MAYORS_HOME_H

#include "entity_pool_updates.h"
#include "stage_loading.h"
#include "stage_tables.h"
#include "auto_nav.h"

extern ActorFunc *g_pokteMayorsHomeActorTypes[];
extern ModelFunc *g_pokteMayorsHomeModelTypes[];
extern SceneObjectFunc g_pokteMayorsHomeObjectTypes[];
extern UnitFunc g_pokteMayorsHomeUnitTypes[];
extern SmallEntityFunc g_pokteMayorsHomeSmallTypes[];
extern SpawnTrigger *g_pokteMayorsHomeSpawnTriggers[];
extern GroupSpawn *g_pokteMayorsHomeSpawnGroups[];
extern EventSceneStepFunc g_pokteMayorsHomeEventScenes[];
extern AutoNavMarker g_pokteMayorsHomeAutoNavExits[];
extern uint32_t g_pokteMayorsHomeAutoNavTargets[];

void PreparePokteMayorsHomeArea(void);

#endif
