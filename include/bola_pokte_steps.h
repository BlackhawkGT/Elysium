#ifndef MML2_BOLA_POKTE_STEPS_H
#define MML2_BOLA_POKTE_STEPS_H

#include "state_tables.h"

void Bola_Pokte_AppearInDustRings(Actor *self);
void Bola_Pokte_PlayCue2Animations(Actor *self);
void Bola_Pokte_HideOnCue3(Actor *self);
void Bola_Pokte_ShowThenVanishOnCues(Actor *self);
extern ActorFunc g_bolaPokteSceneSteps[4];

#endif
