#include "character_functions.h"
#include "state_tables.h"

void Johnny_DefensePlatform_Init(Actor *self);
void Johnny_DefensePlatform_RunStep(Actor *self);
void Johnny_DefensePlatform_CarriedOrThrown(Actor *self);

/* 0x80104C9C in DAT/ST15T.BIN */
ActorFunc g_johnnyDefensePlatformStates[] = {
    Johnny_DefensePlatform_Init,
    Johnny_DefensePlatform_RunStep,
    Johnny_DefensePlatform_CarriedOrThrown,
};
