#ifndef MML2_ROCKET_EXHAUST_H
#define MML2_ROCKET_EXHAUST_H

#include "scalar_types.h"
#include "state_tables.h"

#define g_eventScenePart (g_eventScene.part)
extern ModelFunc g_rocketExhaustSteps[3];
extern uint8_t g_rocketExhaustBrightnessSteps[28];

#include "game_globals.h"

#endif
