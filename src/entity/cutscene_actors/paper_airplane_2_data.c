#include "game_functions.h"
#include "state_tables.h"

void PaperAirplane_Init(Model *self);
void PaperAirplane_Glide(Model *self);

/* 0x800F226C */
ModelFunc g_paperAirplaneStates[] = {
    PaperAirplane_Init,
    PaperAirplane_Glide,
    RemoveModelState,
};
