#include "inmii_steps.h"
#include "scalar_types.h"
#include "state_tables.h"

void Inmii_Init(Actor *self);
void Inmii_RunStep(Actor *self);
void Inmii_ExplodeAndDropPickups(Actor *self);

/* 0x80107A9C */
ActorFunc g_inmiiStates[] = {
    Inmii_Init,
    Inmii_RunStep,
    Inmii_ExplodeAndDropPickups,
};

void Inmii_StartWalking(Actor *self);
void Inmii_EmergeFromWall(Actor *self);
void Inmii_Walk(Actor *self);
void Inmii_WalkAwayAndVanish(Actor *self);
void Inmii_Fall(Actor *self);

/* 0x80107AA8 */
ActorFunc g_inmiiWalkSteps[] = {
    Inmii_StartWalking, Inmii_EmergeFromWall, Inmii_Walk, Inmii_WalkAwayAndVanish, Inmii_Fall,
};

/* 0x80107ABC */
int16_t g_unusedInmiiThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};

/* 0x80107A90 */
CollisionCylinder g_inmiiExtraCollisionShapes[1] = {
    { 0, 0, 0, 80, -80, 80 },
};
