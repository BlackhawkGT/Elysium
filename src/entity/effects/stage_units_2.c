#include "ps1_libc.h"
#include "entity.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "units.h"

/* 0x800F57B4 */
void DrawColoredFadeQuads(Unit *self, EnergyBallBurstData *data)
{
    uint32_t *packet;
    uint32_t brightness;
    uint32_t size;
    uint32_t red, green, blue;
    uint32_t value;

    packet = g_nextEffectPacket;
    size = (uint16_t)self->spawn.values.spawnValue * (12 - data->timer) >> 4;
    brightness = data->timer * 32;
    red = data->red * brightness >> 8;
    green = data->green * brightness >> 8;
    blue = data->blue * brightness >> 8;
    value = (green << 8) | 0xf0000000;
    value = red | value | blue << 16;
    packet[3] = packet[9] = packet[15] = 0x22000000;
    packet[1] = packet[7] = value;
    memcpy(&value, &self->position, sizeof(value));
    packet[2] = packet[8] = packet[14] = value;
    packet[4] = packet[10] = packet[16] = 0x20000 | (uint16_t)self->position.z;
    packet[5] = ((size - 16) << 16) | size;
    packet[11] = ((size + 16) << 16) | size;
    packet[0] = packet[6] = packet[12] = 0x4000;
    packet[17] = (size - 16) << 16;
    red = data->red * brightness >> 8;
    green = data->green * brightness >> 8;
    blue = data->blue * brightness >> 8;
    value = (green << 8) | 0xf0000000;
    value = red | value | blue << 16;
    packet[13] = value;
    packet += 18;
    g_nextEffectPacket = packet;
}
