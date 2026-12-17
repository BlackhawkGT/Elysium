#ifndef MML2_EXPLOSION_PARTICLES_H
#define MML2_EXPLOSION_PARTICLES_H

#include "entity.h"
#include "explosion_work.h"

void Explosion_StartParticle(Model *self, ExplosionWork *data);
void Explosion_DrawParticles(Model *self, ExplosionWork *data, int size);

#endif
