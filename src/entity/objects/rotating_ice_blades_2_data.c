#include "game_functions.h"
#include "state_tables.h"

void RotatingIceBlades_Init(Model *self);
void RotatingIceBlades_Spin(Model *self);
void RotatingIceBlades_StartRemoval(Model *self);

/* 0x800FECB8 in DAT/ST2DT.BIN */
ModelFunc g_rotatingIceBladesStates[] = {
    RotatingIceBlades_Init,
    RotatingIceBlades_Spin,
    RotatingIceBlades_StartRemoval,
    RemoveModelState,
};
