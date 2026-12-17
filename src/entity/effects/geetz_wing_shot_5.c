#include "geetz_wing_shot.h"
#include "packet_tags.h"

/* 0x800F1874 */
void DrawGeetzWingShotSprites(SceneObject *object)
{
    GeetzWingShotSprites *packet;
    packet = (GeetzWingShotSprites *)g_nextEffectPacket;
    packet->outer.colorCode = 0x2ee02040;
    packet->inner.colorCode = 0x2e404040;
    packet->outer.xy = packet->inner.xy = (uint16_t)object->position.components.x.parts.units |
                                          ((uint32_t)object->position.components.y.parts.units << 16);
    packet->outer.z = packet->inner.z = object->position.components.z.parts.units;
    packet->outer.uv2 = packet->inner.uv2 = 0x3f00;
    packet->outer.uv0Clut = packet->inner.uv0Clut = 0x7c922000;
    packet->outer.uv1Tpage = 0x2f201f;
    packet->inner.uv1Tpage = 0xf201f;
    packet->outer.uv3 = packet->inner.uv3 = 0x3f1f;
    packet->outer.sizeAngle = packet->inner.sizeAngle = ((GEETZ_WING_SHOT_DATA(object)->lifetime & 0xf) << 23) | 0x80;
    packet->outer.x3y3 = packet->inner.x3y3 = 0;
    packet->glow.code = 0xf0e02040;
    packet->glow.clut = 0x22000000;
    packet->glow.xy0 = (uint16_t)object->position.components.x.parts.units |
                       ((uint32_t)object->position.components.y.parts.units << 16);
    packet->glow.xy1 = (uint16_t)object->position.components.z.parts.units | 0x20000;
    packet->glow.wh = GEETZ_WING_SHOT_PACKED_GLOW_SIZE;
    packet->glow.tag = 0x4000;
    ++packet;
    g_nextEffectPacket = (uint32_t *)packet;
}
