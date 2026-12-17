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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_shoebafun_data[] = {
    {"DAT/ST26T.BIN", (void *)&g_shoebafunTrapSteps, sizeof(g_shoebafunTrapSteps)},
    {"DAT/ST27T.BIN", (void *)&g_shoebafunTrapSteps, sizeof(g_shoebafunTrapSteps)},
    {"DAT/ST34T.BIN", (void *)&g_shoebafunTrapSteps, sizeof(g_shoebafunTrapSteps)},
    {"DAT/ST40T.BIN", (void *)&g_shoebafunTrapSteps, sizeof(g_shoebafunTrapSteps)},
    {"DAT/ST41T.BIN", (void *)&g_shoebafunTrapSteps, sizeof(g_shoebafunTrapSteps)},
    {"DAT/ST42T.BIN", (void *)&g_shoebafunTrapSteps, sizeof(g_shoebafunTrapSteps)},
    {0},
};
