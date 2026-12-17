#ifndef MML2_MAIN_CONTROLLER_POLL_H
#define MML2_MAIN_CONTROLLER_POLL_H

#include "controller.h"

#define MAIN_CONTROLLER_SECOND_PORT 0x10

void PollBothControllerStates(void);
void DecodeControllerState(void *state, int deviceIndex);
void SetControllerRepeatRates(unsigned delay, unsigned rate);

#endif
