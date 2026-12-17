#include "defense_area_sliding_door.h"
#include "game_functions.h"
#include "state_tables.h"
#include "scalar_types.h"

void DefenseAreaSlidingDoor_Init(Model *self);
void DefenseAreaSlidingDoor_WaitForPlayer(Model *self);
void DefenseAreaSlidingDoor_SlideOpen(Model *self);

/* 0x80101534 in DAT/ST41T.BIN */
ModelFunc g_defenseAreaSlidingDoorStates[] = {
    DefenseAreaSlidingDoor_Init,
    DefenseAreaSlidingDoor_WaitForPlayer,
    DefenseAreaSlidingDoor_SlideOpen,
    RemoveModelState,
};

/* 0x8010150C in DAT/ST41T.BIN */
CollisionShape g_slidingDoorCollisionShape[2] = {
    { -32, 32, -64, 0, -32, 32 },
    { 0, 0, 0, 64, -256, 256 },
};

/* 0x80101524 in DAT/ST41T.BIN */
uint16_t g_slidingDoorLockFlags[8] = {
    0x684, 0x685, 0x686, 0x684, 0x685, 0x686, 0x687, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_defense_area_sliding_door_data[] = {
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaSlidingDoorStates, sizeof(g_defenseAreaSlidingDoorStates)},
    {"DAT/ST41T.BIN", (void *)&g_slidingDoorCollisionShape, sizeof(g_slidingDoorCollisionShape)},
    {"DAT/ST41T.BIN", (void *)&g_slidingDoorLockFlags, sizeof(g_slidingDoorLockFlags)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaSlidingDoorStates, sizeof(g_defenseAreaSlidingDoorStates)},
    {"DAT/ST42T.BIN", (void *)&g_slidingDoorCollisionShape, sizeof(g_slidingDoorCollisionShape)},
    {"DAT/ST42T.BIN", (void *)&g_slidingDoorLockFlags, sizeof(g_slidingDoorLockFlags)},
    {0},
};
