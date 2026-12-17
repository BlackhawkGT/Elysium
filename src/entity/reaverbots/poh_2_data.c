#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F9F24 in DAT/ST1001T.BIN */
CollisionShape g_pohCollisionShape = {
    -96, 96, -288, 0, -96, 96,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_poh_2_data[] = {
    {"DAT/ST1001T.BIN", (void *)&g_pohCollisionShape, sizeof(g_pohCollisionShape)},
    {"DAT/ST10T.BIN", (void *)&g_pohCollisionShape, sizeof(g_pohCollisionShape)},
    {"DAT/ST1101T.BIN", (void *)&g_pohCollisionShape, sizeof(g_pohCollisionShape)},
    {"DAT/ST11T.BIN", (void *)&g_pohCollisionShape, sizeof(g_pohCollisionShape)},
    {"DAT/ST1D01T.BIN", (void *)&g_pohCollisionShape, sizeof(g_pohCollisionShape)},
    {"DAT/ST1DT.BIN", (void *)&g_pohCollisionShape, sizeof(g_pohCollisionShape)},
    {0},
};
