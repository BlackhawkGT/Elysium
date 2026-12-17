#include "state_tables.h"
#include "scalar_types.h"

void NinoCrateWorker_WaitForSignal(Actor *self);
void NinoCrateWorker_CarryCrateIn(Actor *self);
void NinoCrateWorker_WalkBack(Actor *self);
void NinoCrateWorker_PlayAnimationsThenWalkBack(Actor *self);

/* 0x801058A0 */
ActorFunc g_ninoCrateWorkerSteps[] = {
    NinoCrateWorker_WaitForSignal,
    NinoCrateWorker_CarryCrateIn,
    NinoCrateWorker_WalkBack,
    NinoCrateWorker_PlayAnimationsThenWalkBack,
};

/* 0x80105880 */
CollisionShape g_ninoCrateWorkerCollisionShape[2] = {
    { -32, 32, -180, 0, -32, 32 },
    { 0, 0, 0, 64, -160, 64 },
};
