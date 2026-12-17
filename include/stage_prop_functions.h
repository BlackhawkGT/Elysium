#ifndef MML2_STAGE_PROP_FUNCTIONS_H
#define MML2_STAGE_PROP_FUNCTIONS_H

#include "scalar_types.h"
#include "handler_tables.h"

struct Model;
struct PropData;

extern void (*g_defensePlatformBPropsLiftSteps[])(struct Model *self);
extern void (*g_pokteMayorsHomePropsStates[4])(struct Model *self);
/* 0x80104F4C */
extern ModelFunc g_defensePlatformAPropsStates[2];
/* 0x80105AE4 */
extern ModelFunc g_defensePlatformBPropsStates[2];

void DefensePlatformBProps_RunLift(struct Model *self);
void DefensePlatformBProps_BattleLiftWaitAtTop(struct Model *self);
void KimotomaEProps_TakeDamageIfBreakable(struct Model *self);
void KimotomaEProps_TakeDamage(struct Model *self);
void YosyonkeCityProps_RunLiftState(struct Model *self);
void YosyonkeCityProps_UpdateKickedObject(struct Model *self);

int LowerStageProp(struct Model *self);
uint32_t IsPlayerRidingEntity(uint8_t *self);
void TryPlayerLiftStageProp(struct Model *self, struct PropData *data);
void FlyingShipDockProps_WaitForLift(struct Model *self);
void Stage00Props_Init(struct Model *self);
void InitModelVariantOrRemove(struct Model *self);
void IcefieldProps_SetFlagWhenExamined(struct Model *self);

#endif
