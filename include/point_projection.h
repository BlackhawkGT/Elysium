#ifndef MML2_POINT_PROJECTION_H
#define MML2_POINT_PROJECTION_H

#include "effect_sprite.h"
#include "scalar_types.h"

void SetRotAndTransMatrix(MATRIX *matrix);
int CullWorldPrimitive(EffectSprite *primitive, short *point, int *viewPosition, short *screenPosition, int scaleUp);
int BuildBillboardTransform(uint32_t *point, uint16_t *screenPosition);

#endif
