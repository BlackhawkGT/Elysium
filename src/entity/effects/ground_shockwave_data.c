#include "ground_shockwave.h"
#include "handler_tables.h"
#include "scalar_types.h"
#include "state_tables.h"

void GroundShockwave_Init(Model *self, GroundShockwaveWork *data);
void GroundShockwave_ExpandAndHit(Model *self, GroundShockwaveWork *data);

/* 0x80101088 in DAT/ST0FT.BIN */
GroundShockwaveStateFunc g_groundShockwaveStates[] = {
    GroundShockwave_Init,
    GroundShockwave_ExpandAndHit,
};

/* 0x80101070 in DAT/ST0FT.BIN */
GroundShockwaveTexture g_groundShockwaveTextures[3] = {
    { 0x2E, 0x7C10, 256, 22 },
    { 0x2E, 0x7DD1, 64, 12 },
    { 0x2E, 0x7DD1, 256, 22 },
};
