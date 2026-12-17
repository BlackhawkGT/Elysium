#ifndef MML2_COMMON_MAP_H
#define MML2_COMMON_MAP_H

#include "map_rooms.h"
#include "scalar_types.h"

void DrawMinimapGuildAndTutorialRuins(void);

/* For each group of rooms, the rooms and each room's first visited-cell bit. */
extern MapScreenRoom *g_commonMapRooms[];
extern uint16_t *g_commonMapRoomCells[];
/* For each group of rooms, the visited-cell bit of the group's first room. */
extern uint16_t g_commonMapFirstCells[];

#endif
