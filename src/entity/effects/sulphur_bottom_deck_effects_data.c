#include "state_tables.h"

void SulphurBottomDeckUnit_DrawScrollingSprite(Unit *self);
void SulphurBottomDeckUnit_DrawAnimatedSpriteRows(Unit *self);
void SulphurBottomDeckUnit_DrawAnimatedSprite(Unit *self);
void SulphurBottomDeckUnit_DrawFadingGlowDisk(Unit *self);
void SulphurBottomDeckUnit_DrawFlashWithRays(Unit *self);
void SulphurBottomDeckUnit_PulseScreenTint(Unit *self);
void SulphurBottomDeckUnit_DrawFlickeringGlowDisk(Unit *self);

/* 0x800F9A78 */
UnitFunc g_sulphurBottomDeckUnitVariants[] = {
    SulphurBottomDeckUnit_DrawScrollingSprite,    SulphurBottomDeckUnit_DrawAnimatedSpriteRows,
    SulphurBottomDeckUnit_DrawAnimatedSprite,     SulphurBottomDeckUnit_DrawFadingGlowDisk,
    SulphurBottomDeckUnit_DrawFlashWithRays,      SulphurBottomDeckUnit_PulseScreenTint,
    SulphurBottomDeckUnit_DrawFlickeringGlowDisk,
};
