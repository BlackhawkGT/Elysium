#include "game_functions.h"
#include "jakko_step_tables.h"
#include "state_tables.h"

void Jakko_StartSwoopIn(Actor *self);
void Jakko_SwoopIn(Actor *self);
void Jakko_PauseThenAttack(Actor *self);
void Jakko_StartRiseFromGround(Actor *self);
void Jakko_CirclePlayer(Actor *self);
void Jakko_FlankTarget(Actor *self);
void Jakko_SpinInPlace(Actor *self);
void Jakko_ShootAtPlayer(Actor *self);

/* 0x800FD360 in DAT/ST0E01T.BIN */
ActorFunc g_jakkoSwoopInSteps[] = {
    Jakko_StartSwoopIn,
    Jakko_SwoopIn,
    Jakko_PauseThenAttack,
};

/* 0x800FD36C in DAT/ST0E01T.BIN */
ActorFunc g_jakkoRiseSteps[] = {
    Jakko_StartRiseFromGround,
    Jakko_RiseFromGround,
};

/* 0x800FD37C in DAT/ST0E01T.BIN */
ActorFunc g_jakkoCircleSteps[] = {
    Jakko_CirclePlayer,
    Jakko_FlankTarget,
    Jakko_SpinInPlace,
    Jakko_ShootAtPlayer,
};
