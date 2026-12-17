#include "state_tables.h"

/* 0x801013E8 */
PaddedShortVector g_founderStatueCarryPoint = { 0, -120, -176, 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_kimotoma_founder_statue_2_data[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_founderStatueCarryPoint, sizeof(g_founderStatueCarryPoint)},
    {"DAT/ST3CT.BIN", (void *)&g_founderStatueCarryPoint, sizeof(g_founderStatueCarryPoint)},
    {0},
};
