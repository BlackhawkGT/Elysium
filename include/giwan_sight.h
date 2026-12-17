#ifndef MML2_GIWAN_SIGHT_H
#define MML2_GIWAN_SIGHT_H

#include "entity.h"

/* Bits Giwan_CheckSeesPlayer adds to its result: the sight line to the player is not confirmed yet, and the player
   is within 600 units. */
#define GIWAN_SIGHT_PENDING 0x40
#define GIWAN_PLAYER_NEAR 0x80

int Giwan_CheckSeesPlayer(Actor *self, int halfAngle);
uint32_t Giwan_CountLostSight(Actor *self, int sightRange);
uint32_t Giwan_CheckSightWhileChasing(Actor *self, int sightRange);
extern uint8_t g_giwanHitCooldowns[16];

#endif
