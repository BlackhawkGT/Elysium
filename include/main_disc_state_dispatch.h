#ifndef MML2_MAIN_DISC_STATE_DISPATCH_H
#define MML2_MAIN_DISC_STATE_DISPATCH_H

#include "main_disc_queue_dispatch.h"
#include "main_state_words.h"
#include "state_tables.h"

typedef void (*MainDiscStateCallback)(DiscReadState *);

extern MainDiscStateCallback g_discStateHandlers[12];

void StartNextDiscRequest(DiscReadState *record);
int CheckDiscReadError(DiscReadState *record);
void RunDiscReadState(DiscReadState *record);

#endif
