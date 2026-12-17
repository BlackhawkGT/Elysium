#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "geetz_wingtip_trail_work.h"
#include "machine_functions.h"
#include "packet_tags.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800EB070 */
void Rocket_DrawRandomAngleSprite(Actor *self)
{
    uint32_t positionZ;
    EffectSprite *packet;
    uint32_t angle;
    packet = (EffectSprite *)g_nextEffectPacket;
    ((EffectSprite *)g_nextEffectPacket)->colorCode = 0x2e808080;
    packet->xy = ((uint32_t)(uint16_t)self->position.components.y.parts.units << 16) |
                 self->position.components.x.parts.units & 0xffff;
    packet->uv0Clut = 0x7d1360e0;
    positionZ = (uint16_t)self->position.components.z.parts.units;
    packet->uv1Tpage = 0xf60ff;
    packet->z = positionZ;
    packet->uv2 = 0x7fe0;
    packet->uv3 = 0x7fff;
    NEXT_RANDOM2();
    angle = g_randomSeed & ANGLE_MASK;
    packet->sizeAngle = angle << 16 | 0xd0;
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
}

/* 0x800EB114 */
void Rocket_DrawRandomAngleSpriteAdditive(Actor *self)
{
    uint32_t positionZ;
    EffectSprite *packet;
    uint32_t angle;
    packet = (EffectSprite *)g_nextEffectPacket;
    ((EffectSprite *)g_nextEffectPacket)->colorCode = 0x2e808080;
    packet->xy = ((uint32_t)(uint16_t)self->position.components.y.parts.units << 16) |
                 self->position.components.x.parts.units & 0xffff;
    packet->uv0Clut = 0x7d1360e0;
    positionZ = (uint16_t)self->position.components.z.parts.units;
    packet->uv1Tpage = 0x2f60ff;
    packet->z = positionZ;
    packet->uv2 = 0x7fe0;
    packet->uv3 = 0x7fff;
    NEXT_RANDOM2();
    angle = g_randomSeed & ANGLE_MASK;
    packet->sizeAngle = angle << 16 | 0xd0;
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
}
