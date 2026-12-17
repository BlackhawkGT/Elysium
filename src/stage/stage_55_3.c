#include "license_exam.h"
#include "draw_env.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "main_draw_commands.h"
#include "packet_tags.h"
#include "entity.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F5208 */
void DrawLicenseExamTimer(SmallEntity *self)
{
    DrawLicenseExamTime();
}

/* 0x800F5228 */
void DrawLicenseExamTime(void)
{
    uint32_t color = 0x808080;
    uint32_t *packet;
    uint16_t *spot;
    uint16_t *column;
    uint32_t count;
    uint32_t divisor;
    uint32_t x;
    uint32_t y;
    uint32_t frames;
    uint32_t totalSeconds;
    uint32_t hundredths;
    uint32_t minutes;
    uint32_t seconds;

    if (g_screenWipeActive == 0) {
        packet = g_nextPacket;
        if (((uint32_t)g_stageSharedValues.examTimeLeft + 1) % 15 != 0 || g_gameplayState.location.bytes.area == 0) {
            spot = g_timerFrameTextureSpots;
            count = 2;
            do {
                packet[0] = 0x9000000;
                packet[1] = color | 0x2c000000;
                packet[2] = (spot[1] << 16) | spot[0];
                packet[3] = (spot[5] << 8) | 0x3c380000 | spot[4];
                packet[4] = (spot[1] << 16) | spot[2];
                packet[5] = (spot[5] << 8) | 0xe0000 | spot[6];
                packet[6] = (spot[3] << 16) | spot[0];
                packet[7] = (spot[7] << 8) | spot[4];
                packet[8] = (spot[3] << 16) | spot[2];
                packet[9] = (spot[7] << 8) | spot[6];
                addPrims(&g_currentDrawBuffer->orderingTable[2], packet, packet);
                packet += 10;
                spot += 8;
            } while (count-- > 0);
        }
        frames = g_stageSharedValues.examTimeLeft;
        totalSeconds = frames / 30;
        hundredths = (frames % 30) * 100 / 30;
        minutes = totalSeconds / 60;
        seconds = totalSeconds % 60;
        column = g_timerDigitColumns;
        divisor = 10;
        count = 1;
        do {
            x = *column++;
            y = (minutes / divisor) * 8;
            packet[0] = 0x9000000;
            packet[1] = color | 0x2c000000;
            packet[2] = x | 0x120000;
            packet[3] = y | 0x3c388000;
            packet[4] = (x + 8) | 0x120000;
            packet[5] = (y + 8) | 0xe8000;
            packet[6] = x | 0x220000;
            packet[7] = y | 0x9000;
            packet[8] = (x + 8) | 0x220000;
            packet[9] = (y + 8) | 0x9000;
            addPrims(&g_currentDrawBuffer->orderingTable[2], packet, packet);
            packet += 10;
            minutes %= divisor;
            divisor /= 10;
        } while (count-- > 0);
        divisor = 10;
        count = 1;
        do {
            x = *column++;
            y = (seconds / divisor) * 8;
            packet[0] = 0x9000000;
            packet[1] = color | 0x2c000000;
            packet[2] = x | 0x120000;
            packet[3] = y | 0x3c388000;
            packet[4] = (x + 8) | 0x120000;
            packet[5] = (y + 8) | 0xe8000;
            packet[6] = x | 0x220000;
            packet[7] = y | 0x9000;
            packet[8] = (x + 8) | 0x220000;
            packet[9] = (y + 8) | 0x9000;
            addPrims(&g_currentDrawBuffer->orderingTable[2], packet, packet);
            packet += 10;
            seconds %= divisor;
            divisor /= 10;
        } while (count-- > 0);
        divisor = 10;
        count = 1;
        do {
            x = *column++;
            y = (hundredths / divisor) * 8;
            packet[0] = 0x9000000;
            packet[1] = color | 0x2c000000;
            packet[2] = x | 0x120000;
            packet[3] = y | 0x3c388000;
            packet[4] = (x + 8) | 0x120000;
            packet[5] = (y + 8) | 0xe8000;
            packet[6] = x | 0x220000;
            packet[7] = y | 0x9000;
            packet[8] = (x + 8) | 0x220000;
            packet[9] = (y + 8) | 0x9000;
            addPrims(&g_currentDrawBuffer->orderingTable[2], packet, packet);
            packet += 10;
            hundredths %= divisor;
            divisor /= 10;
        } while (count-- > 0);
        g_nextPacket = packet;
    }
}

extern SmallEntityFunc g_licenseExamTimerStates[];

/* 0x800F5198 */
void UpdateLicenseExamTimer(SmallEntity *self)
{
    g_licenseExamTimerStates[self->state](self);
}
