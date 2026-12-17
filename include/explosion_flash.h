#ifndef MML2_EXPLOSION_FLASH_H
#define MML2_EXPLOSION_FLASH_H

#include "entity.h"
#include "scalar_types.h"

#define EXPLOSION_FLASH_RAY_COUNT 16

void ExplosionFlash_DrawRays(Unit *self, uint8_t *rays);
void ExplosionFlash_DrawFadingSprites(Unit *self, uint8_t *data);
void ExplosionFlash_DrawGlowAndRays(Unit *self, uint8_t *rays);
void DrawThreeFadingSprites(Unit *self, void *argument);

#endif
