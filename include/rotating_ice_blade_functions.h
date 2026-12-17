#ifndef MML2_ROTATING_ICE_BLADE_FUNCTIONS_H
#define MML2_ROTATING_ICE_BLADE_FUNCTIONS_H

#include "scalar_types.h"
#include "object_model_numbers.h"
#include "game_globals.h"
#include "sine_cosine_table.h"

struct Model;

typedef struct IceBladeScreenPoint {
    short x, y;
} IceBladeScreenPoint;

#define g_rotatingIceBladesDamagedModel (*(uint8_t(*)[6])(void *)&g_rotatingIceBladesModels[2])

void RotatingIceBlades_AddHitCapsule(struct Model *self, int horizontal, int vertical);
void RotatingIceBlades_AddHitSpheres(struct Model *self);

#endif
