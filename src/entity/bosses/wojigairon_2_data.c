#include "state_tables.h"
#include "cell_area.h"
#include "scalar_types.h"

void Wojigairon_StompTowardPlayer(Actor *self);
void Wojigairon_BreatheFireAndBackAway(Actor *self);
void Wojigairon_RetreatAndRecover(Actor *self);
void Wojigairon_LaunchHomingOrbs(Actor *self);
void Wojigairon_PoundDebrisOntoPlayer(Actor *self);
void Wojigairon_StompTowardPlayerReleasingOrbs(Actor *self);
void Wojigairon_BreatheFireStanding(Actor *self);
void Wojigairon_CloseRangeAttack(Actor *self);
void Wojigairon_SprayFlameAtPlayer(Actor *self);
void Wojigairon_SaulKadaWindows_Variant2_PaceUntilPlayerAtWindow(Actor *self);
void Wojigairon_SaulKadaWindows_Variant2_SmashWindow(Actor *self);

/* 0x800F6700 in DAT/ST3302T.BIN */
ActorFunc g_wojigaironSteps[] = {
    Wojigairon_StompTowardPlayer,   Wojigairon_BreatheFireAndBackAway, Wojigairon_RetreatAndRecover,
    Wojigairon_LaunchHomingOrbs,    Wojigairon_PoundDebrisOntoPlayer,  Wojigairon_StompTowardPlayerReleasingOrbs,
    Wojigairon_BreatheFireStanding, Wojigairon_CloseRangeAttack,       Wojigairon_SprayFlameAtPlayer,
};

/* 0x800FB258 */
ActorFunc g_wojigaironWindowsSteps[] = {
    Wojigairon_SaulKadaWindows_Variant2_PaceUntilPlayerAtWindow,
    Wojigairon_SaulKadaWindows_Variant2_SmashWindow,
};

/* 0x800F66FC in DAT/ST3302T.BIN */
uint8_t g_wojigaironFightStatsRows[4] = {
    0,
    0,
    1,
    0,
};

/* 0x800F6774 in DAT/ST3302T.BIN */
int16_t g_wojigaironRetreatWaypoints[22] = {
    -3072, 2048, -1536, 2560, 1536,  2560, 3072,  2560,  3072,  1024,  3072,
    -1024, 3072, -3584, 1536, -3584, -512, -3584, -2560, -3584, -3072, -1024,
};

/* 0x800F67F4 in DAT/ST3302T.BIN */
CellArea g_wojigaironStandingFireReturnArea = { -5, -6, 10, 10 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_wojigairon_2_data[] = {
    {"DAT/ST26T.BIN", (void *)&g_wojigaironWindowsSteps, sizeof(g_wojigaironWindowsSteps)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironFightStatsRows, sizeof(g_wojigaironFightStatsRows)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironRetreatWaypoints, sizeof(g_wojigaironRetreatWaypoints)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironStandingFireReturnArea, sizeof(g_wojigaironStandingFireReturnArea)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironSteps, sizeof(g_wojigaironSteps)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironFightStatsRows, sizeof(g_wojigaironFightStatsRows)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironRetreatWaypoints, sizeof(g_wojigaironRetreatWaypoints)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironStandingFireReturnArea, sizeof(g_wojigaironStandingFireReturnArea)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironSteps, sizeof(g_wojigaironSteps)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironFightStatsRows, sizeof(g_wojigaironFightStatsRows)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironRetreatWaypoints, sizeof(g_wojigaironRetreatWaypoints)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironStandingFireReturnArea, sizeof(g_wojigaironStandingFireReturnArea)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironSteps, sizeof(g_wojigaironSteps)},
    {0},
};
