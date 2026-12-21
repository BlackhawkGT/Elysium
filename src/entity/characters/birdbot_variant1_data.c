#include "character_functions.h"
#include "entity_helpers.h"
#include "state_tables.h"

void Birdbot_InitBesideParent(Actor *self);
void Birdbot_Variant1_RunStep(Actor *self);
void Birdbot_RunVariant1State(Actor *self);

/* 0x801049CC in DAT/ST15T.BIN */
ActorFunc g_birdbotVariant1States[] = {
    Birdbot_InitBesideParent, Birdbot_Variant1_RunStep, Birdbot_RunVariant1State,
    Birdbot_DieAndSpawnPilot, RemoveActorState,
};
