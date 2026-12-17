#include "ps1_libds.h"
#include "main_disc_volume_rise.h"

/* 0x8001B1BC */
void FadeDiscVolumeFromZero(uint32_t volume)
{
    DslATV mix;
    uint32_t level;

    if (g_gameplayState.monoSound == 0) {
        level = 0;
        do {
            mix.val0 = level;
            mix.val1 = 0;
            mix.val2 = level;
            mix.val3 = 0;
            DsMix(&mix);
            level++;
        } while (level <= volume);
    } else {
        level = 0;
        do {
            mix.val0 = level >> 1;
            mix.val1 = level >> 1;
            mix.val2 = level >> 1;
            mix.val3 = level >> 1;
            DsMix(&mix);
            level++;
        } while (level <= volume);
    }
}
