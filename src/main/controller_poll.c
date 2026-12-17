#include "main_controller_poll.h"

/* 0x800115F8 */
void PollBothControllerStates(void)
{
    DecodeControllerState(&g_controller0, 0);
    DecodeControllerState(&g_controller1, MAIN_CONTROLLER_SECOND_PORT);
}
