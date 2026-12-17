#ifndef MML2_FIREBALL_RENDER_H
#define MML2_FIREBALL_RENDER_H

#include "scalar_types.h"

struct SceneObject;
void AddColoredSprite(struct SceneObject *self, unsigned x, unsigned y, unsigned color, unsigned command);
uint32_t GetPulsingColor(uint32_t phase, int brightness);

#endif
