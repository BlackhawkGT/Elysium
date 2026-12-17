#include "frame_counter.h"
#include "rising_sprite_stream.h"
#include "gpu_primitives.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"

/* 0x800FA14C */
void RisingSpriteStream_Update(Unit *self, StreamUnitData *data)
{
    if (self->variant & 0x80)
        RiseAndFadeSprite(self, data);
    else
        RisingSpriteStream_EmitSprites(self, data);
}

/* 0x800FEF64 */
void RiseAndFadeSprite(Unit *self, StreamUnitData *data)
{
    uint16_t cluts[1];
    RisingSpritePacket *packet;
    int depth;

    cluts[0] = 0x7dd1;
    if (data->timer < 16) {
        data->brightness = data->timer * 8;
    }
    if (data->timer-- < 0) {
        RemoveUnit(self);
        return;
    }
    self->position.y += data->speed;
    packet = (RisingSpritePacket *)g_nextEffectPacket;
    depth = self->spawn.values.spawnValue;
    packet->colorCode = (data->brightness << 16) | (data->brightness << 8) | data->brightness | 0xf8000000;
    packet->mode = 0x22000000;
    packet->xy = (uint32_t)self->position.y << 16 | (uint16_t)self->position.x;
    packet->z = (uint16_t)self->position.z | 0x1010000;
    packet->depth = (uint32_t)depth << 16;
    packet->tag = (g_frameCounter & 0x3f) << 16 | 0x1010;
    packet->uv0Clut = (uint32_t)cluts[self->variant & 0x7f] << 16 | 0x2848;
    packet->uv1Tpage = 0x2f3757;
    packet++;
    g_nextEffectPacket = (uint32_t *)packet;
}
