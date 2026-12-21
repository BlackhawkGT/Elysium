#include "scalar_types.h"

extern uint16_t g_commonMapRoomCells0[];
extern uint16_t g_commonMapRoomCells1[];
extern uint16_t g_commonMapRoomCells2[];

/* 0x800F083C in DAT/ST4AT.BIN, ST4DT.BIN, ST50T.BIN and ST55T.BIN */
uint16_t *g_commonMapRoomCells[3] = {
    g_commonMapRoomCells0,
    g_commonMapRoomCells1,
    g_commonMapRoomCells2,
};

/* 0x800F0834 in DAT/ST4AT.BIN */
uint16_t g_commonMapFirstCells[4] = {
    514,
    535,
    706,
    0,
};
