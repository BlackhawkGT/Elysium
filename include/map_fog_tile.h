#ifndef MML2_MAP_FOG_TILE_H
#define MML2_MAP_FOG_TILE_H

#include "map_drawing.h"

#define fogDepths (((MapTileFastMemory *)FAST_MEMORY(0x1F800000))->tile.zz)

void DrawFarFoggedMapTile(int cellX, int cellZ, short tile);
void DrawNearFoggedMapTile(int cellX, int cellZ, short tile);
void DrawFarFoggedMapTileColorAdjusted(int cellX, int cellZ, short tile);
void DrawNearFoggedMapTileColorAdjusted(int cellX, int cellZ, short tile);

#endif
