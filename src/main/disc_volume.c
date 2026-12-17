#include "ps1_libds.h"
#include "main_disc_volume.h"

/* 0x8001B254 */
void FadeDiscVolumeToZero(int volume)
{
    DslATV mix;
    int level;

    if (g_gameplayState.monoSound == 0) {
        for (level = volume; level >= 0; level--) {
            mix.val0 = level;
            mix.val1 = 0;
            mix.val2 = level;
            mix.val3 = 0;
            DsMix(&mix);
        }
    } else {
        for (level = volume; level >= 0; level--) {
            mix.val0 = level >> 1;
            mix.val1 = level >> 1;
            mix.val2 = level >> 1;
            mix.val3 = level >> 1;
            DsMix(&mix);
        }
    }
}
