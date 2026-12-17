#include "draw_env.h"
#include "libgpu.h"
#include "main_video.h"
#include "packet_tags.h"

/* The renderer's command for the ripple, in layer 3 where the PS1 links its sprites */
void LinkScreenRipple(int byFactor, int amount, uint32_t tint, uint8_t *scroll)
{
    uint32_t *packet = g_nextPacket;
    uint32_t *ot = &g_currentDrawBuffer->orderingTable[3];

    setlen(packet, 3);
    packet[1] = SCREEN_RIPPLE_MARK | (byFactor ? SCREEN_RIPPLE_BY_FACTOR : 0) | (uint32_t)(amount & 0xff);
    packet[2] = tint & 0xffffff;
    packet[3] = *scroll & 127;
    addPrim(ot, packet);
    g_nextPacket = packet + 4;
    *scroll = (*scroll + 1) & 127;
}
