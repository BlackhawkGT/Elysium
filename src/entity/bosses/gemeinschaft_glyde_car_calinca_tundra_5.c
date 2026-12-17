#include "effect_sprite.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "units.h"

/* 0x800FB328 */
void QueueTexturedQuadAtPoint(Unit *unit)
{
    uint32_t pointZ;
    EffectSprite *packet;
    packet = (EffectSprite *)g_nextEffectPacket;
    ((EffectSprite *)g_nextEffectPacket)->colorCode = COLOR_WAVE_UNIT_DATA(unit)->colorCodeData.colorCode;
    packet->xy = (uint32_t) * (uint16_t *)&unit->position.y << 16 | unit->position.x & 0xffff;
    pointZ = *(uint16_t *)&unit->position.z;
    packet->uv0Clut = 0x7dd12020;
    packet->z = pointZ;
    packet->uv1Tpage = 0x2f203f;
    packet->uv2 = 0x3f20;
    packet->uv3 = 0x3f3f;
    packet->sizeAngle = (int)COLOR_WAVE_UNIT_DATA(unit)->size;
    packet->x3y3 = 0;
    *(uintptr_t *)&g_nextEffectPacket = (uintptr_t)g_nextEffectPacket + 0x28;
}
