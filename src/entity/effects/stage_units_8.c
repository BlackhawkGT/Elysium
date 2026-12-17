#include "entity.h"
#include "explosion_flash.h"
#include "packet_tags.h"
#include "scalar_types.h"

/* 0x800FBB0C */
void DrawThreeFadingSprites(Unit *self, void *argument)
{
    uint32_t *packet;
    int fade;
    int size;
    uint32_t halfSize;
    fade = self->phase << 5;
    packet = g_nextEffectPacket;
    size = ((uint16_t)self->spawn.values.spawnValue * (12 - self->phase)) >> 4;
    packet[1] = packet[7] = packet[13] = 0xf0000000 | ((uint32_t)(self->subPhase * fade) >> 8) |
                                         (((uint32_t)(self->spawn.settings.spawnSetting3 * fade) >> 8) << 8);
    packet[3] = packet[9] = packet[15] = 0x22000000;
    halfSize = (uint32_t)size >> 1;
    packet[2] = packet[8] = packet[14] = *(uint32_t *)&self->position;
    packet[4] = packet[10] = packet[16] = (uint16_t)self->position.z | 0x20000;
    packet[5] = ((halfSize * 3) & 0xfffc) << 14 | halfSize;
    packet[11] = ((halfSize * 5) & 0xfffc) << 14 | halfSize;
    packet[17] = (size & 0xfffe) << 15;
    packet[0] = packet[6] = packet[12] = 0x4000;
    packet += 18;
    g_nextEffectPacket = packet;
}
