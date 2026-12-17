#ifndef MML2_ELYSIUM_MASTERS_ROOM_H
#define MML2_ELYSIUM_MASTERS_ROOM_H

#include "entity_spawn.h"
#include "state_tables.h"
#include "stage_loading.h"
#include "stage_tables.h"

extern ActorFunc *g_elysiumMastersRoomActorTypes[];
extern ModelFunc *g_elysiumMastersRoomModelTypes[];
extern SceneObjectFunc g_elysiumMastersRoomObjectTypes[];
extern UnitFunc g_elysiumMastersRoomUnitTypes[];
extern SmallEntityFunc g_elysiumMastersRoomSmallTypes[];
extern SpawnTrigger *g_elysiumMastersRoomSpawnTriggers[];
extern GroupSpawn *g_elysiumMastersRoomSpawnGroups[];
extern EventSceneStepFunc g_elysiumMastersRoomEventScenes[];
extern EntitySpawn g_elysiumMastersRoomNpc;

#endif
