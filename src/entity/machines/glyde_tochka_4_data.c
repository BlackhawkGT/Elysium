#include "state_tables.h"

void GlydeTochka_Init(Actor *self);
void GlydeTochka_RunStep(Actor *self);
void GlydeTochka_ExplodeAndDropPickups(Actor *self);

/* 0x801034C4 in DAT/ST1F01T.BIN */
ActorFunc g_glydeTochkaStates[] = {
    GlydeTochka_Init,
    GlydeTochka_RunStep,
    GlydeTochka_ExplodeAndDropPickups,
};
