#ifndef MML2_MAIN_DISC_QUEUE_DISPATCH_H
#define MML2_MAIN_DISC_QUEUE_DISPATCH_H

#include "main_command_queue.h"
#include "main_disc.h"
#include "main_disc_queue.h"

extern MainDiscRequest *g_currentDiscRequest;

void RunDiscSoundRequest(DiscReadState *record);
void RunDiscAudioFadeRequest(DiscReadState *record);

#endif
