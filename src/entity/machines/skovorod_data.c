#include "skovorod.h"
#include "collision_shape.h"
#include "scalar_types.h"

void Skovorod_Init(Model *self);
void Skovorod_FloatAndTakeHits(Model *self);
void Skovorod_SinkAndExplode(Model *self);

/* 0x800714D0 */
ModelFunc g_skovorodStates[] = {
    Skovorod_Init,
    Skovorod_FloatAndTakeHits,
    Skovorod_SinkAndExplode,
};

/* 0x800714C4 */
CollisionCylinder g_skovorodExtraCollisionShapes[1] = {
    { 0, 0, 0, 48, -160, 160 },
};

/* 0x800714FC */
int16_t g_skovorodExplosionSpread[16] = {
    256, 192, 128, 0, -256, -64, -128, 0, 256, 64, 128, 0, -256, -192, -128, 0,
};
