#include "sera_missile_glow_work.h"
#include "state_tables.h"

void SeraMissileGlow_InitGlowParticles(Model *self, SeraMissileGlowWork *data);
void SeraMissileGlow_UpdateGlow(Model *self, SeraMissileGlowWork *data);

/* 0x80101244 */
SeraMissileGlowFunc g_seraMissileGlowStates[] = {
    SeraMissileGlow_InitGlowParticles,
    SeraMissileGlow_UpdateGlow,
};
