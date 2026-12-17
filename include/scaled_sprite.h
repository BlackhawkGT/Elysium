#ifndef MML2_SCALED_SPRITE_H
#define MML2_SCALED_SPRITE_H

#include "effects_small.h"
#include "entity.h"

extern uint32_t g_scaledSpriteColors[4];
extern uint32_t g_pl00r0fScaledSpriteColors[4];

void AddScaledSprite(EntityBody *self, PlayerWeaponData *data, int scaleShift);
void QueueScaledEffectSprite(EntityBody *self, PlayerWeaponData *data, int scaleShift);

#endif
