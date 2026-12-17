#ifndef MML2_FLICKER_SPRITE_H
#define MML2_FLICKER_SPRITE_H

#include "electric_ball.h"
#include "game_macros.h"

#define EFFECT_PACKET_FIELD(packet, field) ((packet)[offsetof(EffectPacket, field) / sizeof(uint32_t)])

void AddFlickerSprite(Unit *self);

#endif
