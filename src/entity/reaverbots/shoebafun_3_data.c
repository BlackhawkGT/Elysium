#include "game_globals.h"
#include "machines_small.h"
#include "state_tables.h"

void Shoebafun_Init(Actor *self, ShoebafunData *data);
void Shoebafun_RunStep(Actor *self, ShoebafunData *data);

/* 0x801012C0 in DAT/ST41T.BIN */
void (*g_shoebafunStates[])(Actor *self, ShoebafunData *data) = {
    Shoebafun_Init,
    Shoebafun_RunStep,
};
