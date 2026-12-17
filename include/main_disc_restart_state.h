#ifndef MML2_MAIN_DISC_RESTART_STATE_H
#define MML2_MAIN_DISC_RESTART_STATE_H

#include "main_disc_files.h"
#include "main_disc_queue_dispatch.h"
#include "main_functions.h"
#include "main_threads.h"

void ProcessDiscRestart(DiscReadState *state);
void RunDiscRestartTask(void);

#endif
