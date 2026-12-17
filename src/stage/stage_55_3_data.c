#include "spawner_initializers.h"
#include "state_tables.h"
#include "scalar_types.h"

void DrawLicenseExamTimer(SmallEntity *self);

/* 0x800F8DD0 */
SmallEntityFunc g_licenseExamTimerStates[] = {
    ResetSpawnerAndStart,
    DrawLicenseExamTimer,
};

/* 0x800F8DD8 */
uint16_t g_timerFrameTextureSpots[24] = {
    144, 28, 148, 32, 176, 128, 180, 132, 144, 20, 148, 24, 176, 128, 180, 132, 164, 28, 168, 32, 176, 128, 180, 132,
};

/* 0x800F8E08 */
uint16_t g_timerDigitColumns[6] = {
    128, 136, 148, 156, 168, 176,
};
