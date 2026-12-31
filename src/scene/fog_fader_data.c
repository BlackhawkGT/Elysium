#include "fog_fader.h"

void FadeInFogColor(Unit *self, FogFaderWork *data);

/* 0x800FB720 */
void (*g_fogFaderStates[])(Unit *self, FogFaderWork *data) = {
    InitFogFader,
    FadeInFogColor,
    FadeOutFogColor,
};
