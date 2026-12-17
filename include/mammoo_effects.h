#ifndef MML2_MAMMOO_EFFECTS_H
#define MML2_MAMMOO_EFFECTS_H

#include "entity.h"

void Mammoo_SpawnDustAround(Actor *self);
void Mammoo_SpawnDebrisChunk(Actor *self, uint16_t angle, uint8_t big);
void SpawnScatteredDebris(Actor *self);

#endif
