#ifndef MML2_POKTE_CAVERNS_MAP_H
#define MML2_POKTE_CAVERNS_MAP_H

#include "map_rooms.h"
#include "scalar_types.h"

void DrawMinimapPokteCaverns(void);
void DrawMinimapPokteCaverns_PokteCavernsB(void);

extern MapScreenRoom g_pokteCavernsMapRooms[];
extern MapScreenRoom g_pokteCavernsBPokteCavernsMapRooms[];
extern uint16_t g_pokteCavernsRoomVisitStarts[];

#endif
