#include "effect_functions.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "scalar_types.h"
#include "sera_room_chair.h"
#include "state_tables.h"

/* 0x800F48A4 */
Handler g_seraRoomChairScene0Steps[] = {
    0, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
};

/* 0x800F48BC */
ModelFunc *g_seraRoomChairSceneSteps[1] = {
    g_seraRoomChairScene0Steps,
};

void SeraRoomChair_Init(Model *self);

/* 0x800F4898 */
ModelFunc g_seraRoomChairStates[] = {
    SeraRoomChair_Init,
    SeraRoomChair_RunState,
    RemoveModelState,
};

/* 0x800F62E0 */
uint8_t *g_seraRoomChairData = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_sera_room_chair_data[] = {
    {"DAT/ST1CT.BIN", &g_seraRoomChairData, sizeof(g_seraRoomChairData)},
    {0},
};
