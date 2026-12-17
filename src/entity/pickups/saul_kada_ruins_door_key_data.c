#include "state_tables.h"

void SaulKadaRuinsDoorKey_BounceThenSpin(Model *self);

/* 0x800F69A0 in DAT/ST3302T.BIN */
ModelFunc g_saulKadaRuinsDoorKeySteps[] = {
    SaulKadaRuinsDoorKey_BounceThenSpin,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_pickups_saul_kada_ruins_door_key_data[] = {
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsDoorKeySteps, sizeof(g_saulKadaRuinsDoorKeySteps)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsDoorKeySteps, sizeof(g_saulKadaRuinsDoorKeySteps)},
    {0},
};
