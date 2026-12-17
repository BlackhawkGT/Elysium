#include "fingerii_calbania_controller.h"
#include "state_tables.h"

void Fingerii_CalbaniaPlains_Init(Actor *self);
void Fingerii_CalbaniaPlains_RunStep(Actor *self);
void Fingerii_CalbaniaPlains_RunExitStep(Actor *self);

/* 0x800FFF98 */
ActorFunc g_fingeriiCalbaniaPlainsStates[] = {
    Fingerii_CalbaniaPlains_Init,
    Fingerii_CalbaniaPlains_RunStep,
    Fingerii_CalbaniaPlains_RunExitStep,
};
