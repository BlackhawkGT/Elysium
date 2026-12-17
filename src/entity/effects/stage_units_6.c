#include "ps1_libgte.h"
#include "entity.h"
#include "attached_glow_states.h"
#include "game_globals.h"
#include "game_functions.h"
#include "packet_tags.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "scene_packed_projection.h"

/* 0x800F4130 */
void AttachedGlow_DrawTrail(Unit *self)
{
    short depth;
    AttachedEntityWork *attachment = &((AttachedEntityData *)self)->attachment.work;
    unsigned int i;
    uint32_t *slot;
    TrailScreenPair screen;
    ScenePackedCoordinates position;
    uint32_t size;
    uint32_t *packet;
    unsigned color;
    unsigned tailColor;
    int scale;
    short normalY;
    short normalX;
    depth = 0;
    if (self->step <= 3) {
        self->step++;
    }
    position = GetAttachedEntityPosition(self);
    size = ProjectRenderVector(&position.x, self->phase, &depth);
    TransformPlayerRenderVector(&position.x, screen.coordinates);
    attachment->trail[3] = attachment->trail[2];
    attachment->trail[2] = attachment->trail[1];
    attachment->trail[1] = attachment->trail[0];
    CopyScreenPoint(&attachment->trail[0], &screen.points[0]); /* frame interpolation */
    if (size == 0 || depth < 96) {
        return;
    }
    packet = g_nextEffectPacket;
    color = g_unitGlowColors[self->subPhase] * 36;
    packet[1] = color | 0xf1000000;
    packet[3] = color * 2 | 0x22000000;
    CopyScreenPoint(&packet[2], &attachment->trail[0]); /* frame interpolation */
    packet[4] = depth & 0xffff | 0x30000;
    packet[5] = size & 0xffff;
    packet[0] = 0x4000;
    packet += 6;
    g_nextEffectPacket = packet;
    packet = g_nextPacket;
    slot = g_orderingTable + depth;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = 0xe1000220;
    packet += 2;
    i = self->step - 1;
    while (i-- > 0) {
        color = g_unitGlowColors[self->subPhase] * ((3 - i) << 2) * 4;
        tailColor = g_unitGlowColors[self->subPhase] * ((2 - i) << 2) * 4;
        screen.coordinates[0] = attachment->trail[i].x - attachment->trail[i + 1].x;
        screen.coordinates[1] = attachment->trail[i].y - attachment->trail[i + 1].y;
        scale =
            SquareRoot0(screen.coordinates[0] * screen.coordinates[0] + screen.coordinates[1] * screen.coordinates[1]);
        if (scale == 0) {
            scale = 1;
        }
        scale = (int)(size << 10) / scale;
        normalX = (short)(screen.coordinates[1] * scale + 0x600 >> 10) - 1;
        normalY = (short)(screen.coordinates[0] * scale + 0x600 >> 10) - 1;
        screen.coordinates[0] = attachment->trail[i].x - normalX;
        screen.coordinates[1] = attachment->trail[i].y - normalY;
        screen.coordinates[2] = attachment->trail[i + 1].x - normalX;
        screen.coordinates[3] = attachment->trail[i + 1].y - normalY;
        packet[0] = PACKET_TAG(packet + 9, 8);
        packet[1] = color | 0x3a000000;
        packet[3] = color * 2;
        packet[5] = tailColor;
        packet[7] = tailColor * 2;
        packet[2] = screen.xy[0];
        packet[4] = *(uint32_t *)&attachment->trail[i];
        packet[6] = screen.xy[1];
        packet[8] = *(uint32_t *)&attachment->trail[i + 1];
        packet += 9;
        screen.coordinates[0] = attachment->trail[i].x + normalX;
        screen.coordinates[1] = attachment->trail[i].y + normalY;
        screen.coordinates[2] = attachment->trail[i + 1].x + normalX;
        screen.coordinates[3] = attachment->trail[i + 1].y + normalY;
        packet[0] = PACKET_TAG(packet + 9, 8);
        packet[1] = color * 2 | 0x3a000000;
        packet[3] = color;
        packet[5] = tailColor * 2;
        packet[7] = tailColor;
        packet[2] = *(uint32_t *)&attachment->trail[i];
        packet[4] = screen.xy[0];
        packet[6] = *(uint32_t *)&attachment->trail[i + 1];
        packet[8] = screen.xy[1];
        packet += 9;
    }
    FIGlowTrail(self, &position.x, self->phase, size, attachment->trail, self->step, g_unitGlowColors[self->subPhase], packet); /* frame interpolation */
    if (g_nextPacket != packet - 2) {
        packet[-9] = *slot | 0x8000000;
        *slot = PACKET_LINK(g_nextPacket);
        g_nextPacket = packet;
    }
}
