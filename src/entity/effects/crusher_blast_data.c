#include "collision_shape.h"
#include "crusher_blast_initialization.h"
#include "crusher_blast_states.h"
#include "handler_tables.h"
#include "sera_laser_beam.h"
#include "state_tables.h"

void CrusherBlast_Explode(Model *self, CrusherBlastWork *state);

/* 0x8010BE28 in COMMON/PL00R02.BIN */
void (*g_crusherBlastStates[3])(Model *self, CrusherBlastWork *state) = {
    CrusherBlast_Init,
    CrusherBlast_WaitToDetonate,
    CrusherBlast_Explode,
};

/* 0x8010BE1C */
CollisionShape g_crusherBlastBox = { -1, 1, -1, 1, -1, 1 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_crusher_blast_data[] = {
    {"COMMON/PL00R02.BIN", &g_crusherBlastBox, sizeof(g_crusherBlastBox)},
    {0},
};
