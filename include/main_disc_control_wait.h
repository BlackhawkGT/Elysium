#ifndef MML2_MAIN_DISC_CONTROL_WAIT_H
#define MML2_MAIN_DISC_CONTROL_WAIT_H

#include "libds.h"

int WaitAndSendDiscCommand(uint8_t command, uint8_t *parameters, uint8_t *result);

#endif
