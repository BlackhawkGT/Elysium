#include "state_tables.h"
#include "game_functions.h"

void Johnny_AnimateEarlyCues(Actor *self);
void Johnny_AnimateLaterCues(Actor *self);

/* 0x80107228 in DAT/ST1703T.BIN */
ActorFunc g_johnnyCueAnimationSteps[] = {
    Johnny_AnimateEarlyCues,
    Johnny_AnimateLaterCues,
};

void Johnny_WalkInAndStop(Actor *self);
void DoNothingForActor(Actor *self);

/* 0x8010721C in DAT/ST1703T.BIN */
ActorFunc g_johnnyWalkInSteps[] = {
    Johnny_WalkInAndStop,
    DoNothing,
    DoNothingForActor,
};
