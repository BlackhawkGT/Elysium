#include "state_tables.h"
#include "townsperson_idle.h"
#include "scalar_types.h"

void Townsperson_LookAtPlayerWhenNear(Actor *self);
void Townsperson_IdleAndTurnRandomly(Actor *self);
void Townsperson_StandStill(Actor *self);

/* 0x800EE270 in DAT/ST1AT.BIN */
ActorFunc g_townspersonIdleKinds[] = {
    Townsperson_LookAtPlayerWhenNear,
    Townsperson_IdleAndTurnRandomly,
    Townsperson_StandStill,
};

/* 0x800EF664 in DAT/ST00T.BIN */
uint16_t g_townspersonWatchTimes[16] = {
    180, 120, 180, 240, 180, 300, 180, 240, 180, 300, 180, 240, 180, 120, 180, 240,
};
