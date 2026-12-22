#include "game_globals.h"
#include "machines_small.h"
#include "shoebafun_steps.h"
#include "state_tables.h"

void Shoebafun_WaitForPlayer(Actor *self);
void Shoebafun_RiseFromGround(Actor *self, ShoebafunData *data);
void Shoebafun_TryToCatchPlayer(Actor *self);
void Shoebafun_HoldPlayer(Actor *self, ShoebafunData *data);
void Shoebafun_ReleasePlayer(Actor *self);
void Shoebafun_SinkIntoGround(Actor *self, ShoebafunData *data);

/* 0x801012C8 in DAT/ST41T.BIN */
Handler g_shoebafunTrapSteps[] = {
    Shoebafun_WaitForPlayer, Shoebafun_RiseFromGround, Shoebafun_TryToCatchPlayer,
    Shoebafun_HoldPlayer,    Shoebafun_ReleasePlayer,  Shoebafun_SinkIntoGround,
};

void Shoebafun_Init(Actor *self, ShoebafunData *data);
void Shoebafun_RunStep(Actor *self, ShoebafunData *data);

/* 0x801012C0 in DAT/ST41T.BIN */
void (*g_shoebafunStates[])(Actor *self, ShoebafunData *data) = {
    Shoebafun_Init,
    Shoebafun_RunStep,
};
