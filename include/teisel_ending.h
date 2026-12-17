#ifndef MML2_TEISEL_ENDING_H
#define MML2_TEISEL_ENDING_H

#include "face_animation.h"
#include "state_tables.h"

extern FaceCue g_teiselEndingTalkFromFrame40MouthCues[4];
extern Handler g_teiselEndingStates[];
void Teisel_Ending_RunStep(Actor *self, void *scene);

#endif
