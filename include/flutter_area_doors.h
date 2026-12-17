#ifndef MML2_FLUTTER_AREA_DOORS_H
#define MML2_FLUTTER_AREA_DOORS_H

#include "area_door.h"
#include "scalar_types.h"
#include "stage_spawner_data.h"

/* Area 1's doors, an AreaDoor list whose first door (the exit) the stage points somewhere new each time. */
typedef struct FlutterArea1DoorList {
    signed char id;
    uint8_t param;
    uint8_t style;
    uint8_t _03;
    int16_t lockedMessage;
    uint8_t exitStage;
    uint8_t exitArea;
    AreaDoorSpot exitTrigger;
    SceneVariantPair exitArrival; /* the exit's destination spot, copied as 8 bytes */
    AreaDoor remainingDoors[6];
} FlutterArea1DoorList;

extern FlutterArea1DoorList g_flutterAArea1Doors;

#define g_flutterAExitArea g_flutterAArea1Doors.exitArea
#define g_flutterAExitStage g_flutterAArea1Doors.exitStage
#define g_flutterAExitArrival g_flutterAArea1Doors.exitArrival

#endif
