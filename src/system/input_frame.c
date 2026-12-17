#include "controller.h"
#include "game_functions.h"
#include "scalar_types.h"

/* 0x80011E30 */
void ResetControllerTapsAndRepeats(ControllerState *pad)
{
    *(uint32_t *)&pad->doubleTapped = 0; /* doubleTapped and repeat */
    *(uint32_t *)&pad->doubleTapState[0] = 0;
    *(uint32_t *)&pad->doubleTapState[4] = 0;
    *(uint32_t *)&pad->doubleTapTimer[0] = 0;
    *(uint32_t *)&pad->doubleTapTimer[4] = 0;
    *(uint32_t *)&pad->repeatCounter[0] = 0;
    *(uint32_t *)&pad->repeatCounter[4] = 0;
    *(uint32_t *)&pad->repeatCounter[8] = 0;
}

/* 0x80011DDC */
void SetControllerRepeatRates(unsigned delay, unsigned rate)
{
    g_controller1.repeatDelay = (uint8_t)delay;
    g_controller0.repeatDelay = (uint8_t)delay;
    g_controller1.repeatRate = (uint8_t)rate;
    g_controller0.repeatRate = (uint8_t)rate;
}
