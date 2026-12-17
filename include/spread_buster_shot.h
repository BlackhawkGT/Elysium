#ifndef MML2_SPREAD_BUSTER_SHOT_H
#define MML2_SPREAD_BUSTER_SHOT_H

#include "entity.h"
#include "effects_small.h"
#include "collision_shape.h"

void AddDoubleGlowSprites(Effect *self, PlayerWeaponData *unusedData);
void AddOrangeSprite(Effect *unusedSelf, PlayerWeaponData *unusedData);
extern CollisionShape g_spreadBusterShotCollisionShape;

#endif
