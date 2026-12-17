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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_rotating_ice_blades_2_data[] = {
    {"DAT/ST2DT.BIN", (void *)&g_rotatingIceBladesStates, sizeof(g_rotatingIceBladesStates)},
    {"DAT/ST2ET.BIN", (void *)&g_rotatingIceBladesStates, sizeof(g_rotatingIceBladesStates)},
    {0},
};
