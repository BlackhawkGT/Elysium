#include "collision_shape.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "skovorod.h"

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

void Skovorod_RockAfterHit(Model *self);

/* 0x800714DC */
ModelFunc g_skovorodRockSteps[] = {
    DoNothing,
    Skovorod_RockAfterHit,
};

/* 0x800714E4 */
int16_t g_skovorodDamagedShipSmokeSpots[3][4] = {
    { 256, -512, -106, 0 },
    { 640, 256, -106, 0 },
    { 384, 2048, -140, 0 },
};
