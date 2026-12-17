#include "game_functions.h"
#include "game_globals.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "main_draw_commands.h"

/* 0x8003C700 */
void EmitSolidColorPrimitive(void)
{
    uint32_t *prim;
    uint32_t *ot;
    if (g_screenWipeActive == 0) {
        prim = g_nextPacket;
        ot = g_orderingTable;
        /* A white TILE over the whole screen, sized for the current screen mode. */
        prim[1] = 0x60ffffff;
        prim[2] = 0;
        prim[3] = ((g_screenMode >> 1) + 1) * 320 | ((((g_screenMode + 1) >> 1) + 1) * 240) << 16;
        prim[0] = ot[1] | 0x3000000;
        ot[1] = PACKET_ADDRESS(prim);
        g_nextPacket = prim + 4;
    }
}

/* 0x8003C7A8 */
void EmitTexturedScreenPrimitive(uint32_t color)
{
    uint32_t *packet;
    uint32_t *ot;
    uint32_t *old;
    if (g_screenWipeActive == 0) {
        packet = g_nextPacket;
        ot = g_orderingTable;
        old = packet;
        /* The color's top nibble selects the blend mode; a full-screen TILE follows the texture page. */
        packet[1] = (color >> 24 & 0xf0) | 0xe1000200;
        packet[0] = PACKET_TAG(packet + 2, 1);
        packet += 2;
        packet[1] = (color & 0xfffffff) | 0x60000000;
        packet[2] = 0;
        packet[3] = ((g_screenMode >> 1) + 1) * 320 | ((((g_screenMode + 1) >> 1) + 1) * 240) << 16;
        packet += 4;
        *(packet - 4) = ot[1] | 0x3000000;
        ot[1] = PACKET_ADDRESS(old);
        g_nextPacket = packet;
    }
}
