#ifndef MML2_FLUTTER_MAP_H
#define MML2_FLUTTER_MAP_H

#include "map_page_menu.h"
#include "map_rooms.h"

typedef struct FlutterMapRoom {
    int16_t x, y;
    uint8_t floor, floorCount, placer, roomNameStyle;
} FlutterMapRoom;

typedef void (*FlutterMapPlacement)(int *x, int *y);

extern FlutterMapPlacement g_flutterMapPlacers[3];
extern MapSpriteEntry *g_flutterMapFloorSprites[3];
extern FlutterMapRoom g_flutterMapRooms[18];

void DrawMapFlutter(void);
void DrawMapFlutter_ScrollToPlayerOnFloor0(int *outX, int *outY);
void DrawMapFlutter_ScrollToPlayerOnFloor1(int *outX, int *outY);
void DrawMapFlutter_ScrollToPlayerOnFloor2(int *outX, int *outY);

#endif
