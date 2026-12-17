#ifndef MML2_MAIN_DISC_REQUESTS_H
#define MML2_MAIN_DISC_REQUESTS_H

#include "main_disc.h"

void PauseCurrentStream(void);
void QueueDiscStop(void);
void QueueDiscSound(uint32_t sound);
void QueueDiscAudioFade(uint32_t argument, uint32_t step, uint32_t delay);

#endif
