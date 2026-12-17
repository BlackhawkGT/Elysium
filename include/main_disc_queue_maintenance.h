#ifndef MML2_MAIN_DISC_QUEUE_MAINTENANCE_H
#define MML2_MAIN_DISC_QUEUE_MAINTENANCE_H

#include "main_disc.h"
#include "main_state_words.h"

extern MainDiscRequest g_discRequestQueue[16];

void ResumeDiscRequestWhenReady(DiscReadState *record);
void ShiftDiscRequestQueue(void);
void QueueMissingDiscFileRequest(void);

#endif
