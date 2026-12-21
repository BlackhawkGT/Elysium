#include "collision_shape.h"
#include "state_tables.h"

/* 0x8010B7DC */
CollisionShape g_busterCannonBox = { -32, 32, -32, 32, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_effects_3_data[] = {
    {"COMMON/PL00R03.BIN", &g_busterCannonBox, sizeof(g_busterCannonBox)},
    {0},
};
