#ifndef MML2_FIREBALL_H
#define MML2_FIREBALL_H

#include "scalar_types.h"

struct SceneObject;

void AddFireballSprite(short *position, uint32_t color, uint32_t size, uint32_t blendMode);
void Fireball_TurnTowardPlayer(struct SceneObject *self, int unused, int step);
void Fireball_SpawnColoredStageUnit(const void *unused, uint16_t *position, uint32_t color);

#endif
