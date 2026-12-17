#ifndef MML2_MAIN_DISC_CALLBACKS_H
#define MML2_MAIN_DISC_CALLBACKS_H

#include "libds.h"
#include "main_disc.h"

void DiscPauseCallback(uint8_t interrupt, uint8_t *result);
void DiscStopCallback(uint8_t interrupt, uint8_t *result);

#endif
