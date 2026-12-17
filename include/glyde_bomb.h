#ifndef MML2_GLYDE_BOMB_H
#define MML2_GLYDE_BOMB_H

#include "entity.h"

void GlydeBomb_CarriedOrThrown(Model *self);
void GlydeBomb_WaitForReleaseSignal(Model *self);
void GlydeBomb_Carried(Model *self);
void FallAndBounceGlydeBomb(Model *self);

#endif
