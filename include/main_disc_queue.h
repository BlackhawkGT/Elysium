#ifndef MML2_MAIN_DISC_QUEUE_H
#define MML2_MAIN_DISC_QUEUE_H

#include "main_state_words.h"

/* No parameter list: one caller passes its disc task, the others pass nothing, and nothing reads it. */
int PauseDisc();
int StopDisc(void);

void RunDiscPauseRequest(DiscReadState *record);
void RunDiscStopRequest(DiscReadState *record);

#endif
