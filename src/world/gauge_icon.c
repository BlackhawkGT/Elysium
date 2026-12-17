#include "draw_env.h"
#include "game_globals.h"
#include "gauges.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "world_functions.h"

/* 0x800BC9C0 */
void DrawGauge1(Gauge *gauge)
{
    PacketCursor *cursor = (PacketCursor *)&g_nextPacket;
    uint32_t *orderingLink;
    uint32_t *packetEnd;
    uint32_t *head = cursor->packet;
    orderingLink = &g_currentDrawBuffer->orderingTable[2];
    packetEnd = DrawGaugeFrame(gauge, head, 214);
    packetEnd[-5] = *orderingLink | 0x04000000;
    *orderingLink = PACKET_LINK(cursor->packet);
    cursor->packet = packetEnd;
}
