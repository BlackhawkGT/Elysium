#include "game_functions.h"
#include "game_globals.h"
#include "object_functions.h"
#include "state_tables.h"

void ToyDuck_RunStep(Model *self);

/* 0x800F2C94 */
ModelFunc g_toyDuckStates[] = {
    ToyDuck_Init,
    ToyDuck_RunStep,
    DoNothing,
};
