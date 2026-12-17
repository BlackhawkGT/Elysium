#ifndef MML2_CALINCA_RUINS_MAP_H
#define MML2_CALINCA_RUINS_MAP_H

#include "map_rooms.h"
#include "scalar_types.h"

extern MapScreenRoom g_calincaRuinsMapRooms[];
extern uint16_t g_calincaRuinsRoomVisitStarts[];
extern uint8_t g_calincaRuinsRoomFloors[];
/* Each room has a list of item markers, each { game flag, unused, x, z }, ended by 0xFFFF. */
extern MapItemMarker *g_calincaRuinsMapMarkers[];

#endif
