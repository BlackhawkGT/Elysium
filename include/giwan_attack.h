#ifndef MML2_GIWAN_ATTACK_H
#define MML2_GIWAN_ATTACK_H

#include "entity.h"

void Giwan_AddAttackHitSphere(Actor *self, short *center, uint32_t radius);
void Giwan_SpawnExplosionBlast(uint8_t kind, int positionX, int positionY, int positionZ);
uint32_t Giwan_SmashMapPieceWithShake(Actor *self, short *spot, int strikeLine);
void Giwan_ReactToHit(Actor *self);

#endif
