#include "dropship_parachute.h"
#include "parachute_cord_drawing.h"
#include <INLINE_C.H>

/* 0x800EB758 */
void DrawParachuteCord(Unit *self, ParachuteCordData *cord)
{
    uint32_t *orderingTableLink;
    uint32_t *packet;
    uint32_t value;
    /* The GTE writes a full word; only its signed low half is tested. */
    int depth;
    SVECTOR start;
    SVECTOR end;
    start.x = cord->dropship->position.components.x.parts.units;
    start.y = cord->dropship->position.components.y.parts.units;
    start.z = cord->dropship->position.components.z.parts.units;
    end.x = cord->parachute->position.components.x.parts.units;
    end.y = cord->parachute->position.components.y.parts.units;
    end.z = cord->parachute->position.components.z.parts.units;
    packet = g_nextPacket;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv3((uint32_t *)&start, (uint32_t *)&end, (uint32_t *)&end);
    packet[4] = 0x52ffffff;
    packet[6] = 0xffffff;
    gte_rtpt_b();
    packet[1] = 0xe1000220;
    packet[2] = 0;
    *packet = PACKET_TAG(packet + 3, 2);
    gte_stsxy01((uint16_t *)(packet + 5), (uint16_t *)(packet + 7));
    gte_stszotz(&depth);
    value = (short)depth;
    if ((int32_t)value <= (int)g_pointDrawDistance && (short)depth >= 48) {
        orderingTableLink = g_orderingTable + value;
        packet[3] = g_orderingTable[value] | 0x4000000;
        *orderingTableLink = PACKET_ADDRESS(packet);
        packet += 8;
        g_nextPacket = packet;
    }
}
