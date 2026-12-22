#include "shoebafun_sparkle.h"
#include "state_tables.h"

void RippleWeaponEffect_DrawShockwaveRipple(Unit *self);
void RippleWeaponEffect_DrawPulsingGlow(Unit *self);
void RippleWeaponEffect_DrawSparkBurst(Unit *self);

/* 0x80107BD0 */
UnitFunc g_rippleWeaponEffectVariants[] = {
    RippleWeaponEffect_DrawShockwaveRipple,
    RippleWeaponEffect_DrawPulsingGlow,
    RippleWeaponEffect_DrawSparkBurst,
};
