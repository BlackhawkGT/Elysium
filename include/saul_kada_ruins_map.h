#ifndef MML2_SAUL_KADA_RUINS_MAP_H
#define MML2_SAUL_KADA_RUINS_MAP_H

#include "map_rooms.h"
#include "scalar_types.h"

void DrawMinimapSaulKadaRuins(void);

extern MapScreenRoom g_saulKadaRuinsMapRooms[];
extern uint16_t g_saulKadaRuinsRoomVisitStarts[];
extern uint8_t g_saulKadaRuinsRoomFloors[];
extern MapItemMarker *g_saulKadaRuinsMapMarkers[];

#endif
