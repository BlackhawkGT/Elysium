#include "state_tables.h"

/* 0x80104D98 in DAT/ST15T.BIN */
signed char g_particleDriftDirections[4] = {
    0,
    1,
    0,
    -1,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_damaging_particles_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_particleDriftDirections, sizeof(g_particleDriftDirections)},
    {"DAT/ST16T.BIN", (void *)&g_particleDriftDirections, sizeof(g_particleDriftDirections)},
    {0},
};
