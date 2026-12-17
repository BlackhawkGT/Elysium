#include "effect_sprite.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F68A4 */
void HarinShot_QueueOpaqueQuad(SceneObject *self)
{
    uint16_t *data;
    EffectSprite *packet;
    uint32_t frameU;
    uint32_t frameRight;
    uint32_t z;
    uint32_t x;
    data = (uint16_t *)&self->data;
    packet = (EffectSprite *)g_nextEffectPacket;
    frameU = data[8];
    packet->colorCode = 0x2c808080;
    x = self->position.components.x.parts.units & 0xffff;
    frameRight = frameU + 0x1f;
    packet->xy = (uint32_t)self->position.components.y.parts.units << 16 | x;
    z = self->position.components.z.parts.units & 0xffff;
    packet->z = z;
    packet->uv0Clut = frameU | 0x7c908000;
    packet->uv1Tpage = frameRight | 0x2f8000;
    packet->uv2 = frameU | 0x9f00;
    packet->uv3 = frameRight | 0x9f00;
    packet->sizeAngle = 60;
    packet->x3y3 = 0;
    data[8] += 0x20;
    if (data[8] >= 0xc0) {
        data[8] = 0;
    }
    g_nextEffectPacket += 10;
}
