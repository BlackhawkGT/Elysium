#include "entity_helpers.h"
#include "harin_states.h"
#include "state_tables.h"

void Harin_Init(Actor *self);
void Harin_RunStep(Actor *self);
void Harin_Die(Actor *self);
void Harin_WaitAndChooseMove(Actor *self);
void Harin_CrawlOnCeiling(Actor *self);
void Harin_WalkTowardPlayer(Actor *self);
void Harin_JumpToCeiling(Actor *self);
void Harin_KnockedOffCeiling(Actor *self);
void Harin_KnockedDown(Actor *self);
void Harin_FireShot(Actor *self);
void Harin_FireThreeShots(Actor *self);
void Harin_FireShotStream(Actor *self);
void Harin_TurnAwayFromWall(Actor *self);

/* 0x80101340 in DAT/ST41T.BIN */
ActorFunc g_harinStates[] = {
    Harin_Init,
    Harin_RunStep,
    Harin_Die,
    RemoveActorState,
};

/* 0x80101350 in DAT/ST41T.BIN */
ActorFunc g_harinSteps[] = {
    Harin_WaitAndChooseMove, Harin_CrawlOnCeiling,   Harin_WalkTowardPlayer, Harin_JumpToCeiling,
    Harin_KnockedOffCeiling, Harin_KnockedDown,      Harin_FireShot,         Harin_FireThreeShots,
    Harin_FireShotStream,    Harin_TurnAwayFromWall,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_harin_data[] = {
    {"DAT/ST41T.BIN", (void *)&g_harinStates, sizeof(g_harinStates)},
    {"DAT/ST41T.BIN", (void *)&g_harinSteps, sizeof(g_harinSteps)},
    {"DAT/ST42T.BIN", (void *)&g_harinStates, sizeof(g_harinStates)},
    {"DAT/ST42T.BIN", (void *)&g_harinSteps, sizeof(g_harinSteps)},
    {0},
};
