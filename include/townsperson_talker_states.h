#ifndef MML2_TOWNSPERSON_TALKER_STATES_H
#define MML2_TOWNSPERSON_TALKER_STATES_H

#include "state_tables.h"

extern ActorDataFunc g_talkingNpcStates[3];
extern ActorDataFunc g_flutterATalkingNpcStates[3];
extern void (*g_fixedMessageNpcSteps[2])(Actor *self, TownspersonTalkerData *data);

#endif
