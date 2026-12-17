#ifndef MML2_NINO_RUINS_MAP_H
#define MML2_NINO_RUINS_MAP_H

#include "map_rooms.h"
#include "scalar_types.h"

void DrawMinimapNinoRuins(void);
void DrawMinimapNinoRuins_NinoRuinsB(void);

extern MapScreenRoom g_ninoRuinsMapRooms[];
extern uint16_t g_ninoRuinsRoomCells[];
extern MapItemMarker *g_ninoRuinsMapMarkers[];
extern MapItemMarker *g_ninoRuinsBNinoRuinsMapMarkers[];

#endif
