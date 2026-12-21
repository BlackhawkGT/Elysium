#include "character_functions.h"

void SetRouteTarget(Actor *self);
void WalkToRouteTarget(Actor *self);
void Townsperson_TakeRandomRouteBranch(Actor *self);
void Townsperson_SteerAwayFromWalls(Actor *self);
void Townsperson_WaitAndWatchPlayer(Actor *self);

/* 0x800EE23C in DAT/ST1AT.BIN */
ActorFunc g_townspersonWalkPhases[5] = {
    SetRouteTarget,
    WalkToRouteTarget,
    Townsperson_TakeRandomRouteBranch,
    Townsperson_SteerAwayFromWalls,
    Townsperson_WaitAndWatchPlayer,
};
