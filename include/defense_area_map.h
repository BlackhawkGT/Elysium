#ifndef MML2_DEFENSE_AREA_MAP_H
#define MML2_DEFENSE_AREA_MAP_H

#include "map_rooms.h"
#include "scalar_types.h"

void DrawMinimapDefenseArea(void);

extern MapScreenRoom g_defenseAreaMapRooms[];
extern uint16_t g_defenseAreaRoomCells[];
extern MapItemMarker *g_defenseAreaMapMarkers[];

#endif
