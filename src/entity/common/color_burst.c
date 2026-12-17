#include "ps1_libc.h"
#include "color_burst.h"
#include "entity.h"
#include "packet_tags.h"

/* 0x800D8794 */
void AddFadingColorSprite(Unit *self, void *unused)
{
    uint32_t *packet;
    uint32_t brightness;
    uint32_t half;
    uint32_t size;
    uint32_t red, green, blue;
    uint32_t value;

    packet = g_nextEffectPacket;
    brightness = self->spawn.settings.spawnSetting4;
    size = (int32_t)((uint16_t)self->spawn.values.spawnValue * (12u - brightness)) >> 4;
    brightness *= 32;
    half = brightness >> 1;
    red = self->step * half >> 8;
    green = self->phase * half >> 8;
    blue = self->subPhase * half >> 8;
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
    red = self->step * brightness >> 8;
    green = self->phase * brightness >> 8;
    blue = self->subPhase * brightness >> 8;
    value = (green << 8) | 0xf0000000;
    value = red | value | blue << 16;
    packet[13] = value;
    packet += 18;
    g_nextEffectPacket = packet;
}
