#ifndef MML2_ELYSIUM_MAP_H
#define MML2_ELYSIUM_MAP_H

#include "minimap_runtime_state.h"
#include "map_rooms.h"
#include "map_screen.h"

void DrawMinimapElysium(void);
void DrawElysiumMinimapByCell(Minimap *minimap);
void DrawElysiumMinimapByPosition(Minimap *minimap);
void DrawMapElysium(void);
void DrawElysiumMapByCell(MapScreen *mapScreen);
void DrawElysiumMapByPosition(MapScreen *mapScreen);

extern MapScreenRoom g_elysiumMapCells[];

#endif
