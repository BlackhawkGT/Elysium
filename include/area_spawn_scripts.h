#ifndef MML2_AREA_SPAWN_SCRIPTS_H
#define MML2_AREA_SPAWN_SCRIPTS_H

#include "auto_nav.h"
#include "entity_spawn.h"
#include "stage_event_state.h"

extern uint32_t g_calincaIslandAutoNavAreas[24];
extern AutoNavMarker g_calincaIslandAutoNavExits[46];
extern EntitySpawn g_flyingShipDockExtraEntities[1];

void PrepareCalincaIslandArea(void);
void UpdateNinoShipDock_FlyingShipDock_Story7To8(StageEventState *state);
void UpdateNinoShipDock_FlyingShipDock_Story10To20(StageEventState *state);

#endif
