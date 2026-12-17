#include "fading_flicker_burst.h"
#include "frame_counter.h"
#include "flicker_sprite.h"
#include "game_globals.h"
#include "game_macros.h"

/* 0x800F9780 */
void AddFlickerSprite(Unit *self)
{
    uint32_t flicker;
    uint32_t *packet;
    uint32_t color;
    int size;

    flicker = g_frameCounter & 3;
    packet = g_nextEffectPacket;
    color = 0x202060;
    color += (flicker << 18) | (flicker << 10) | (flicker << 2);
    EFFECT_PACKET_FIELD(packet, c) = color | 0xf0000000;
    FIEffectColorsJumped(packet, 1); /* frame interpolation */
    EFFECT_PACKET_FIELD(packet, mode) = 0x2204040c;
    EFFECT_PACKET_FIELD(packet, xy) = *(uint32_t *)&self->position;
    EFFECT_PACKET_FIELD(packet, z) = (uint16_t)self->position.z | 0x10000;
    size = FADING_FLICKER_BURST_DATA(self)->size;
    EFFECT_PACKET_FIELD(packet, tex) = (uint32_t)(size >> 3) | (uint32_t)size << 16;
    EFFECT_PACKET_FIELD(packet, tag) = 0x4000;
    g_nextEffectPacket = packet + sizeof(EffectPacket) / sizeof(*packet);
}
