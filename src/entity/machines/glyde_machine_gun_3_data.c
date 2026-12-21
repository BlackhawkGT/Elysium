#include "entity_helpers.h"
#include "state_tables.h"

void GlydeMachineGun_Init(Actor *self);
void GlydeMachineGun_RunStep(Actor *self);
void GlydeMachineGun_ExplodeAndSmoke(Actor *self);

/* 0x80102480 in DAT/ST3001T.BIN */
ActorFunc g_glydeMachineGunStates[] = {
    GlydeMachineGun_Init,
    GlydeMachineGun_RunStep,
    GlydeMachineGun_ExplodeAndSmoke,
    RemoveActorState,
};
