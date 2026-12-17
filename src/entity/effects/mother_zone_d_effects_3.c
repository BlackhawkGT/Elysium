#include "electric_ball.h"
#include "entity.h"
#include "packet_tags.h"
#include "units.h"

/* 0x800F33A0 */
void QueueDoubleGlowSprite(Unit *self, CounterUnitData *data)
{
    EffectPacket *packet = (EffectPacket *)g_nextEffectPacket;

    packet->c = (int16_t)data->timer * 0x100e0e | 0xF0000000;
    packet->mode = 0x22000000;
    packet->xy = *(uint32_t *)&self->position.x;
    packet->z = (uint16_t)self->position.z | 0x30000;
    packet->tex = (int16_t)data->valueData.value << 16;
    packet->tag = 0x60004000;
    packet++;
    packet->c = (int16_t)data->timer * 0xc0000 | 0xF0000000;
    packet->mode = 0x22000000;
    packet->xy = *(uint32_t *)&self->position.x;
    packet->z = (uint16_t)self->position.z | 0x30000;
    packet->tex = (int16_t)data->valueData.value << 18;
    packet->tag = 0x60004000;
    packet++;
    g_nextEffectPacket = (uint32_t *)packet;
}
