#include "handler_tables.h"
#include "state_tables.h"

void Blitzkrieg_WaitThenTurn(Actor *self);
void Blitzkrieg_TurnTowardPlayer(Actor *self);
void Blitzkrieg_LaunchTwoMissiles(Actor *self);
void Blitzkrieg_ThrowGoodsAtPlayer(Actor *self);
void Blitzkrieg_Guard(Actor *self);
void Blitzkrieg_Stagger(Actor *self);
void Blitzkrieg_CollapseAndFadeOut(Actor *self);

/* 0x80100CE0 in DAT/ST3C01T.BIN */
ActorFunc g_blitzkriegSurfaceSteps[] = {
    Blitzkrieg_WaitThenTurn, Blitzkrieg_TurnTowardPlayer, Blitzkrieg_LaunchTwoMissiles,  Blitzkrieg_ThrowGoodsAtPlayer,
    Blitzkrieg_Guard,        Blitzkrieg_Stagger,          Blitzkrieg_CollapseAndFadeOut,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_blitzkrieg_2_data[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegSurfaceSteps, sizeof(g_blitzkriegSurfaceSteps)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegSurfaceSteps, sizeof(g_blitzkriegSurfaceSteps)},
    {0},
};
