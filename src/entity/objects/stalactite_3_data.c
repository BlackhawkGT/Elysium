#include "state_tables.h"
#include "scalar_types.h"

void Stalactite_BounceThenShatter(Model *self);

/* 0x800F6978 in DAT/ST3302T.BIN */
ModelFunc g_stalactiteVariant1Steps[] = {
    Stalactite_BounceThenShatter,
};

/* 0x800F6970 */
uint32_t g_stalactiteHitRadii[2] = {
    96,
    16,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_stalactite_3_data[] = {
    {"DAT/ST3302T.BIN", (void *)&g_stalactiteHitRadii, sizeof(g_stalactiteHitRadii)},
    {"DAT/ST3302T.BIN", (void *)&g_stalactiteVariant1Steps, sizeof(g_stalactiteVariant1Steps)},
    {"DAT/ST33T.BIN", (void *)&g_stalactiteHitRadii, sizeof(g_stalactiteHitRadii)},
    {"DAT/ST33T.BIN", (void *)&g_stalactiteVariant1Steps, sizeof(g_stalactiteVariant1Steps)},
    {0},
};
