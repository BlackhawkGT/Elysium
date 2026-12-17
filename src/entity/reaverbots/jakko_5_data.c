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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_jakko_5_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_jakkoCircleSteps, sizeof(g_jakkoCircleSteps)},
    {"DAT/ST0E01T.BIN", (void *)&g_jakkoRiseSteps, sizeof(g_jakkoRiseSteps)},
    {"DAT/ST0E01T.BIN", (void *)&g_jakkoSwoopInSteps, sizeof(g_jakkoSwoopInSteps)},
    {"DAT/ST0E02T.BIN", (void *)&g_jakkoCircleSteps, sizeof(g_jakkoCircleSteps)},
    {"DAT/ST0E02T.BIN", (void *)&g_jakkoRiseSteps, sizeof(g_jakkoRiseSteps)},
    {"DAT/ST0E02T.BIN", (void *)&g_jakkoSwoopInSteps, sizeof(g_jakkoSwoopInSteps)},
    {"DAT/ST0ET.BIN", (void *)&g_jakkoCircleSteps, sizeof(g_jakkoCircleSteps)},
    {"DAT/ST0ET.BIN", (void *)&g_jakkoRiseSteps, sizeof(g_jakkoRiseSteps)},
    {"DAT/ST0ET.BIN", (void *)&g_jakkoSwoopInSteps, sizeof(g_jakkoSwoopInSteps)},
    {"DAT/ST1001T.BIN", (void *)&g_jakkoCircleSteps, sizeof(g_jakkoCircleSteps)},
    {"DAT/ST1001T.BIN", (void *)&g_jakkoRiseSteps, sizeof(g_jakkoRiseSteps)},
    {"DAT/ST1001T.BIN", (void *)&g_jakkoSwoopInSteps, sizeof(g_jakkoSwoopInSteps)},
    {"DAT/ST10T.BIN", (void *)&g_jakkoCircleSteps, sizeof(g_jakkoCircleSteps)},
    {"DAT/ST10T.BIN", (void *)&g_jakkoRiseSteps, sizeof(g_jakkoRiseSteps)},
    {"DAT/ST10T.BIN", (void *)&g_jakkoSwoopInSteps, sizeof(g_jakkoSwoopInSteps)},
    {"DAT/ST22T.BIN", (void *)&g_jakkoCircleSteps, sizeof(g_jakkoCircleSteps)},
    {"DAT/ST22T.BIN", (void *)&g_jakkoRiseSteps, sizeof(g_jakkoRiseSteps)},
    {"DAT/ST22T.BIN", (void *)&g_jakkoSwoopInSteps, sizeof(g_jakkoSwoopInSteps)},
    {0},
};
