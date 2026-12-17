#include "state_tables.h"

void BonneDrache_Kimotoma_Init(Model *self);
void BonneDrache_Kimotoma_RunVariant(Model *self);

/* 0x801013C8 in DAT/ST3C01T.BIN */
ModelFunc g_bonneDracheKimotomaStates[] = {
    BonneDrache_Kimotoma_Init,
    BonneDrache_Kimotoma_RunVariant,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_bonne_drache_saul_kada_7_data[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_bonneDracheKimotomaStates, sizeof(g_bonneDracheKimotomaStates)},
    {"DAT/ST3CT.BIN", (void *)&g_bonneDracheKimotomaStates, sizeof(g_bonneDracheKimotomaStates)},
    {0},
};
