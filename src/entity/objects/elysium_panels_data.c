#include "game_functions.h"
#include "handler_tables.h"
#include "state_tables.h"

void ElysiumPanels_Init(Model *self);

/* 0x800ECB38 */
ModelFunc g_elysiumPanelsStates[] = {
    ElysiumPanels_Init,
    DoNothing,
};
