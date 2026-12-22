#include "state_tables.h"

#if MML2_REGION_JP
/* 0x800DCB88 */
signed char g_swingingDoorSines[8] = {
    -1, 0, 1, 0, -1, 0, 4, -114,
};
#else
/* 0x800DCB88 */
signed char g_swingingDoorSines[8] = {
    -1, 0, 1, 0, -1, -109, 13, 10,
};
#endif

void SwingingDoor_Init(Model *self);
void SwingingDoor_Swing(Model *self);
void SwingingDoor_Remove(Model *self);

/* Each door's last state is its own copy of RemoveModelState. */
/* 0x800DCB7C in COMMON/GAME.BIN */
void (*g_swingingDoorStates[])(Model *) = {
    SwingingDoor_Init,
    SwingingDoor_Swing,
    SwingingDoor_Remove,
};
