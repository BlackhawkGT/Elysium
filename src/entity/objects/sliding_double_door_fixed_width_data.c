#include "state_tables.h"

/* 0x800DCBB8 in COMMON/GAME.BIN */
signed char g_slidingDoubleDoorFixedWidthSines[8] = {
    -1, 0, 1, 0, -1, 0, 0, 0,
};

void SlidingDoubleDoorFixedWidth_Init(Model *self);
void SlidingDoubleDoorFixedWidth_Slide(Model *self);
void SlidingDoubleDoorFixedWidth_Remove(Model *self);

/* 0x800DCBC0 in COMMON/GAME.BIN */
void (*g_slidingDoubleDoorFixedWidthStates[])(Model *) = {
    SlidingDoubleDoorFixedWidth_Init,
    SlidingDoubleDoorFixedWidth_Slide,
    SlidingDoubleDoorFixedWidth_Remove,
};
