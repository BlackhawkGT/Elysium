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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_johnny_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_johnnyCueAnimationSteps, sizeof(g_johnnyCueAnimationSteps)},
    {"DAT/ST1703T.BIN", (void *)&g_johnnyWalkInSteps, sizeof(g_johnnyWalkInSteps)},
    {"DAT/ST1704T.BIN", (void *)&g_johnnyCueAnimationSteps, sizeof(g_johnnyCueAnimationSteps)},
    {"DAT/ST1704T.BIN", (void *)&g_johnnyWalkInSteps, sizeof(g_johnnyWalkInSteps)},
    {"DAT/ST1706T.BIN", (void *)&g_johnnyCueAnimationSteps, sizeof(g_johnnyCueAnimationSteps)},
    {"DAT/ST1706T.BIN", (void *)&g_johnnyWalkInSteps, sizeof(g_johnnyWalkInSteps)},
    {"DAT/ST17T.BIN", (void *)&g_johnnyCueAnimationSteps, sizeof(g_johnnyCueAnimationSteps)},
    {"DAT/ST17T.BIN", (void *)&g_johnnyWalkInSteps, sizeof(g_johnnyWalkInSteps)},
    {0},
};
