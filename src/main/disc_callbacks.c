#include "main_disc_callbacks.h"

/* 0x8001AEBC */
void DiscPauseCallback(uint8_t interrupt, uint8_t *result)
{
    switch (interrupt) {
        case DslComplete:
            g_discRequestFlags |= DISC_PAUSED;
            return;
        case DslDiskError:
            g_discReadStatus |= 2;
            return;
    }
}

/* 0x8001AFF0 */
void DiscStopCallback(uint8_t interrupt, uint8_t *result)
{
    switch (interrupt) {
        case DslComplete:
            g_discRequestFlags |= DISC_STOPPED;
            return;
        case DslDiskError:
            g_discReadStatus |= 2;
            return;
    }
}
