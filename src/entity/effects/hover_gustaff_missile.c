#include "effect_sprite.h"
#include "entity.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "scene_objects.h"

/* 0x800EE114 */
void QueueTintedQuadAtObject(SceneObject *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    HomingOrbData *data = HOMING_ORB_DATA(self);
    EffectSprite *packet;
    unsigned shade;
    int frameLeft;
    int frameRight;

    frameLeft = self->spawn.values.spawnValue2;
    frameRight = frameLeft + 31;
    shade = (uint8_t)data->brightness;
    shade |= (shade << 16 | shade << 8);
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = shade | 0x2e000000;
    packet->xy = ((uint32_t)(uint16_t)self->position.components.y.parts.units << 16) |
                 (self->position.components.x.parts.units & 0xffff);
    packet->z = self->position.components.z.parts.units & 0xffff;
    packet->uv0Clut = frameLeft | 0x7dd14000;
    packet->uv1Tpage = frameRight | 0x2f4000;
    packet->uv2 = frameLeft | 0x5f00;
    packet->uv3 = frameRight | 0x5f00;
    packet->sizeAngle = (int16_t)data->fade;
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
    self->spawn.values.spawnValue2 = (*(uint16_t *)&self->spawn.values.spawnValue2 + 0x20) & 0xff;
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = shade | 0x2e000000;
    packet->xy = ((uint32_t)(uint16_t)self->position.components.y.parts.units << 16) |
                 (self->position.components.x.parts.units & 0xffff);
    packet->z = self->position.components.z.parts.units & 0xffff;
    packet->uv0Clut = 0x7dd02020;
    packet->uv1Tpage = 0x2f203f;
    packet->uv2 = 0x3f20;
    packet->uv3 = 0x3f3f;
    packet->sizeAngle = (int16_t)data->fade / 2;
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
}
