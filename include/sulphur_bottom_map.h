#ifndef MML2_SULPHUR_BOTTOM_MAP_H
#define MML2_SULPHUR_BOTTOM_MAP_H

#include "map_rooms.h"

typedef struct SulphurBottomRoomOffset {
    int16_t x;
    int16_t y;
    int32_t flag;
} SulphurBottomRoomOffset;

extern SulphurBottomRoomOffset g_sulphurBottomMapRooms[];
extern MapSpriteEntry *g_sulphurBottomMapFloorSprites[];

uint32_t *AddSulphurBottomMapSprites(uint32_t *packet, MapSpriteEntry *sprites, uint32_t color);

#endif
