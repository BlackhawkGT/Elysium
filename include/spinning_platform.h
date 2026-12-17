#ifndef MML2_SPINNING_PLATFORM_H
#define MML2_SPINNING_PLATFORM_H

#include "entity.h"
#include "collision_shape.h"

extern void (*g_spinningPlatformStates[])(Model *);
extern void (*g_spinningPlatformSlidingSteps[])(Model *);
extern void (*g_spinningPlatformSpinningSteps[])(Model *);
extern void (*g_spinningPlatformVariant1MoveSteps[])(Model *);
extern void (*g_spinningPlatformVariant1Kinds[])(Model *);
extern uint8_t g_spinningPlatformVariant2Models[];
extern CollisionShape g_spinningPlatformVariant2CollisionShape;
extern CollisionShape g_spinningPlatformCollisionShape;
extern CollisionCylinder g_spinningPlatformExtraCollisionShapes[1];

void SpinningPlatform_Init(Model *self);
void SpinningPlatform_RunSlidingStep(Model *self);
void SpinningPlatform_RunSpinningStep(Model *self);
int MoveAndRevertOnVerticalHit(Model *entity);
int SpinningPlatform_MoveTowardTargetWithShake(Model *self);
void AddModelBodyHitSphere(Model *model);
void SpinningPlatform_Variant1_RunMoveSteps(Model *self);
void SpinningPlatform_Variant1_ShakeOnSignal(Model *self);
void SpinningPlatform_Variant1_RunVariant(Model *self);

#endif
