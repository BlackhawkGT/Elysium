#ifndef MML2_MAIN_DISC_STREAM_STATE_H
#define MML2_MAIN_DISC_STREAM_STATE_H

#include "main_disc_control_wait.h"
#include "main_state_words.h"

void SetDiscReadMode(DiscReadState *state, uint32_t mode);
void AbortDiscRead(DiscReadState *state);

#endif
