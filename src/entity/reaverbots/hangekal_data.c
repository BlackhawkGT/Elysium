#include "entity_helpers.h"
#include "hangekal.h"
#include "state_tables.h"
#include "hangekal_callbacks.h"
#include "callback_adapters.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"

void Hangekal_Variant1_RunAway(Actor *self, HangekalData *data);
void Hangekal_Init(Actor *self, HangekalData *data);
void Hangekal_RunStep(Actor *self, HangekalData *data);
void Hangekal_RunCarriedSteps(Actor *self, HangekalData *data);
void Hangekal_GetCaught(Actor *self, HangekalData *data);
void Hangekal_ChooseWaitOrWalk(Actor *self, HangekalData *data);
void Hangekal_WaitAndWatch(Actor *self, HangekalData *data);
void Hangekal_WalkAndWatch(Actor *self, HangekalData *data);
void Hangekal_RunAway(Actor *self, HangekalData *data);
void Hangekal_HopInSurprise(Actor *self, HangekalData *data);
void Hangekal_KnockedBack(Actor *self, HangekalData *data);
void Hangekal_LieDownThenGetUp(Actor *self, HangekalData *data);
void Hangekal_FacePlayerAndLeap(Actor *self, HangekalData *data);

/* 0x8010381C */
Handler g_hangekalStates[] = {
    Hangekal_Init, Hangekal_RunStep, Hangekal_RunCarriedSteps, Hangekal_GetCaught, RemoveActorFromDataState,
};

/* 0x80103838 */
HangekalFunc g_hangekalSteps[] = {
    Hangekal_ChooseWaitOrWalk, Hangekal_WaitAndWatch, Hangekal_WalkAndWatch,     Hangekal_RunAway,
    Hangekal_HopInSurprise,    Hangekal_KnockedBack,  Hangekal_LieDownThenGetUp, Hangekal_FacePlayerAndLeap,
};

void Hangekal_Carried(Actor *self, HangekalData *data);

/* 0x80103868 */
HangekalFunc g_hangekalCarriedSteps[] = {
    Hangekal_Carried,
    Hangekal_MoveWithWallBounce,
};

#if MML2_REGION_JP
/* 0x80103870 */
int16_t g_unusedHangekalHalfwords[4] = { 1009, 1010, 1011, 144 };
#else
/* 0x80103894 */
int16_t g_unusedHangekalHalfwords[4] = { 1009, 1010, 1011, 0 };
#endif

void Hangekal_Variant1_Init(Actor *self, HangekalData *data);
void Hangekal_Variant1_RunStep(Actor *self, HangekalData *data);

/* 0x801038A4 */
ActorDataFunc g_hangekalVariant1States[] = {
    Hangekal_Variant1_Init,
    Hangekal_Variant1_RunStep,
    RemoveActorState,
};

void Hangekal_Variant1_ChooseWaitOrWander(Actor *self, HangekalData *data);
void Hangekal_WaitRandomTime(Actor *self, HangekalData *data);
void Hangekal_WanderRandomly(Actor *self, HangekalData *data);
void Hangekal_Variant1_HopInSurprise(Actor *self, HangekalData *data);

/* 0x801038B0 */
HangekalFunc g_hangekalVariant1Steps[] = {
    Hangekal_Variant1_ChooseWaitOrWander, Hangekal_WaitRandomTime, Hangekal_WanderRandomly, Hangekal_Variant1_RunAway,
    Hangekal_Variant1_HopInSurprise,
};

/* 0x801037F0 */
CollisionCylinder g_hangekalExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x80103830 */
uint16_t g_hangekalCaughtFlags[4] = {
    FLAG_HANGEKAL_CAUGHT_FIRST,
    FLAG_HANGEKAL_CAUGHT_SECOND,
    FLAG_HANGEKAL_CAUGHT_THIRD,
    0,
};

/* 0x801038C4 */
signed char g_hangekalVariant1WaitTimes[16] = {
    60, 30, 60, 90, 60, 30, 60, 90, 30, 60, 90, 60, 30, 60, 90, 60,
};
