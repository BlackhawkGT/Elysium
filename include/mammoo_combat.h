#ifndef MML2_MAMMOO_COMBAT_H
#define MML2_MAMMOO_COMBAT_H

#include "entity.h"

#define RUSH_MAMMOO_PLAYER_AHEAD 0x00000400

uint32_t Mammoo_CheckHitDirection(Actor *self);
short RushMammoo_RollAttackChance(Actor *self);

#endif
