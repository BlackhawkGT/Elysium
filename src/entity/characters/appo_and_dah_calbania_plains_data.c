#include "appo_calbania_state.h"
#include "state_tables.h"

void AppoAndDah_CalbaniaPlains_StopAndStartRoute(Actor *self);
void AppoAndDah_CalbaniaPlains_FollowRoute(Actor *self);
void AppoAndDah_CalbaniaPlains_HopUntilPlayerFollows(Actor *self);
void AppoAndDah_CalbaniaPlains_HopAtRouteEnd(Actor *self);
void AppoAndDah_CalbaniaPlains_PauseOnRoute(Actor *self);
void AppoAndDah_CalbaniaPlains_FallToGround(Actor *self);
void AppoAndDah_CalbaniaPlains_KnockedBack(Actor *self);
void AppoAndDah_CalbaniaPlains_HopAtWall(Actor *self);

/* 0x800F56A4 in DAT/ST21T.BIN */
ActorFunc g_appoAndDahCalbaniaPlainsLeadSteps[] = {
    AppoAndDah_CalbaniaPlains_StopAndStartRoute,     AppoAndDah_CalbaniaPlains_FollowRoute,
    AppoAndDah_CalbaniaPlains_HopUntilPlayerFollows, AppoAndDah_CalbaniaPlains_HopAtRouteEnd,
    AppoAndDah_CalbaniaPlains_PauseOnRoute,          AppoAndDah_CalbaniaPlains_FallToGround,
    AppoAndDah_CalbaniaPlains_KnockedBack,           AppoAndDah_CalbaniaPlains_HopAtWall,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_appo_and_dah_calbania_plains_data[] = {
    {"DAT/ST21T.BIN", (void *)&g_appoAndDahCalbaniaPlainsLeadSteps, sizeof(g_appoAndDahCalbaniaPlainsLeadSteps)},
    {"DAT/ST22T.BIN", (void *)&g_appoAndDahCalbaniaPlainsLeadSteps, sizeof(g_appoAndDahCalbaniaPlainsLeadSteps)},
    {0},
};
