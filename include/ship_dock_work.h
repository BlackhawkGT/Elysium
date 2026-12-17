#ifndef MML2_SHIP_DOCK_WORK_H
#define MML2_SHIP_DOCK_WORK_H
#include "entity.h"
#include "stage_spawner_data.h"
typedef struct ShipDockFollower {
    uint8_t state, route, node, slot;
} ShipDockFollower;
typedef struct ShipDockSpawnerWork {
    ShipDockFollower followers[3];
    uint8_t switchedRoutes, gatheredActors;
    uint8_t unused[2];
} ShipDockSpawnerWork;
typedef union ShipDockSpawnerData {
    SmallEntity object;
    struct {
        uint8_t _00[offsetof(SmallEntity, position.x)];
        ShipDockSpawnerWork work;
    } dock;
} ShipDockSpawnerData;
#define SHIP_DOCK_SPAWNER_WORK(e) (&((ShipDockSpawnerData *)(e))->dock.work)
extern ShipDockRoutePoint *g_ninoShipDockRoutes[16];
#endif
