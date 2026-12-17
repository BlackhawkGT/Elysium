#ifndef MML2_JUMPING_HOROKKO_CALLBACKS_H
#define MML2_JUMPING_HOROKKO_CALLBACKS_H

#include "state_tables.h"

extern signed char g_jumpingHorokkoSpinSpeeds[16];
extern signed char g_jumpingHorokkoHomeTurnRates[16];
extern uint8_t g_jumpingHorokkoCooldowns[16];
extern ActorFunc g_jumpingHorokkoFightSteps[18];
extern ActorFunc g_jumpingHorokkoCarriedSteps[2];

#endif
