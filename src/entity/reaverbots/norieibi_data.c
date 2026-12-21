#include "game_functions.h"
#include "norieibi.h"
#include "reaverbot_functions.h"
#include "state_tables.h"

void Norieibi_Init(Actor *self);
void Norieibi_SwimAround(Actor *self);
void Norieibi_TurnAway(Actor *self);
void Norieibi_CircleThenAttack(Actor *self);
void Norieibi_Variant1_Init(Actor *self);
void Norieibi_Variant1_Swim(Actor *self);
void Norieibi_Variant1_OutOfWater(Actor *self);

/* 0x800FC520 in DAT/ST37T.BIN */
ActorFunc g_norieibiStates[] = {
    Norieibi_Init,
    Norieibi_Swim,
    Norieibi_OutOfWater,
    Norieibi_ExplodeAndDropPickups,
};

/* 0x800FC530 in DAT/ST37T.BIN */
ActorFunc g_norieibiSwimSteps[] = {
    Norieibi_SwimAround,
    Norieibi_TurnAway,
    Norieibi_CircleThenAttack,
};

/* 0x800FC56C */
ActorFunc g_smallNorieibiStates[] = {
    Norieibi_Variant1_Init,
    Norieibi_Variant1_Swim,
    Norieibi_Variant1_OutOfWater,
    Norieibi_Variant1_ExplodeAndDropPickups,
};
