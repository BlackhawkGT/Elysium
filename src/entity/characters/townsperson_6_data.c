#include "game_globals.h"
#include "state_tables.h"

void Townsperson_WalkAndLookAround(Actor *self);
void Townsperson_RunIdleKind(Actor *self);
void Townsperson_TalkToPlayer(Actor *self);
void Townsperson_WatchPlayerWhileNear(Actor *self);
void Townsperson_WaitAfterBump(Actor *self);

/* 0x800EE228 in DAT/ST1AT.BIN */
ActorFunc g_townspersonBehaviorSteps[5] = {
    Townsperson_WalkAndLookAround,    Townsperson_RunIdleKind,   Townsperson_TalkToPlayer,
    Townsperson_WatchPlayerWhileNear, Townsperson_WaitAfterBump,
};

void Roll_NinoRoofScene_Init(Actor *self);
void Roll_NinoRoofScene_RunVariant(Actor *self);

/* 0x801072F0 in DAT/ST1802T.BIN */
ActorFunc g_rollNinoRoofSceneStates[] = {
    Roll_NinoRoofScene_Init,
    Roll_NinoRoofScene_RunVariant,
};
