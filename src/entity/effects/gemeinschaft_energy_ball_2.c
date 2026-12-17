#include "callbacks.h"
#include "callbacks_entity.h"
#include "effect_sprite.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "gemeinschaft_energy_ball_work.h"
#include "map_piece.h"
#include "models_misc.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "state_tables.h"

/* 0x800F9D58 */
void GemeinschaftEnergyBall_DrawSpriteAt(Model *self, const int16_t *position, signed char index)
{
    EffectSprite *packet = (EffectSprite *)g_nextEffectPacket;
    unsigned z;
    packet->colorCode = GEMEINSCHAFT_ENERGY_BALL_DATA(self)->colorCode;
    packet->xy = ((uint32_t)(uint16_t)position[1] << 16) | (uint16_t)position[0];
    z = position[2] & 0xffff;
    packet->uv0Clut = 0x7d902020;
    packet->z = z;
    packet->uv1Tpage = 0x2f203f;
    packet->uv2 = 0x3f20;
    packet->uv3 = 0x3f3f;
    packet->sizeAngle = GEMEINSCHAFT_ENERGY_BALL_WORK(self)->values.sprites.spriteSizes[index];
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
}

/* 0x800F9CE4 */
void GemeinschaftEnergyBall_DrawSprite(Model *self)
{
    unsigned z;
    EffectSprite *packet;
    GemeinschaftEnergyBallData *data = GEMEINSCHAFT_ENERGY_BALL_DATA(self);
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = data->colorCode;
    packet->xy = ((uint32_t)(uint16_t)self->position.coordinates.y.parts.units << 16 |
                  (uint16_t)self->position.coordinates.x.parts.units);
    z = (uint16_t)self->position.coordinates.z.parts.units;
    packet->uv0Clut = 0x7d902020;
    packet->z = z;
    packet->uv1Tpage = 0x2f203f;
    packet->uv2 = 0x3f20;
    packet->uv3 = 0x3f3f;
    packet->sizeAngle = data->size;
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
}
