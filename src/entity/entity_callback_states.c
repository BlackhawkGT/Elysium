#include "entity.h"
#include "game_functions.h"
#include "spinning_platform.h"

/* 0x800FB0A0 */
void SpinningPlatform_Variant1_RunVariant(Model *self)
{
    if (self->variant < 0x80) {
        g_spinningPlatformVariant1Kinds[self->variant](self);
        return;
    }
    DoNothing(self);
}
