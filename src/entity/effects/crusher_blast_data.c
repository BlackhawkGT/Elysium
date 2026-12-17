#include "handler_tables.h"
#include "state_tables.h"
#include "crusher_blast_states.h"
#include "crusher_blast_initialization.h"
#include "collision_shape.h"
#include "sera_laser_beam.h"

void SeraLaserBeam_Init(Model *self, SeraLaserBeamWork *data);
void SeraLaserBeam_GlowAtParentPart(Model *self, SeraLaserBeamWork *data);
void SeraLaserBeam_FireBeamToWall(Model *self, SeraLaserBeamWork *data);

/* 0x8010129C */
void (*g_seraLaserBeamStates[])(Model *self, SeraLaserBeamWork *data) = {
    SeraLaserBeam_Init,
    SeraLaserBeam_GlowAtParentPart,
    SeraLaserBeam_FireBeamToWall,
};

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
    {"COMMON/PL00R02.BIN", (void *)&g_crusherBlastBox, sizeof(g_crusherBlastBox)},
    {0},
};
