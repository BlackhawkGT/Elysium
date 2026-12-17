#include "state_tables.h"
#include "scalar_types.h"

void JumpingHorokko_Init(Actor *self);
void JumpingHorokko_Fight(Actor *self);
void JumpingHorokko_RunCarriedSteps(Actor *self);
void JumpingHorokko_ExplodeAndDropPickups(Actor *self);
void JumpingHorokko_SinkIntoGround(Actor *self);

/* 0x80100990 in DAT/ST0FT.BIN */
ActorFunc g_jumpingHorokkoStates[] = {
    JumpingHorokko_Init,
    JumpingHorokko_Fight,
    JumpingHorokko_RunCarriedSteps,
    JumpingHorokko_ExplodeAndDropPickups,
    JumpingHorokko_SinkIntoGround,
};

/* 0x801009A4 in DAT/ST0FT.BIN */
uint32_t g_jumpingHorokkoHitFlags[8] = {
    0, 0, 0, 0x1000, 0x6000, 0x1000, 0, 0,
};

/* 0x80100A24 in DAT/ST0FT.BIN */
uint8_t g_jumpingHorokkoCooldowns[16] = {
    60, 90, 60, 120, 60, 120, 60, 90, 60, 90, 60, 120, 60, 120, 60, 90,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_jumping_horokko_3_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_jumpingHorokkoCooldowns, sizeof(g_jumpingHorokkoCooldowns)},
    {"DAT/ST0FT.BIN", (void *)&g_jumpingHorokkoHitFlags, sizeof(g_jumpingHorokkoHitFlags)},
    {"DAT/ST0FT.BIN", (void *)&g_jumpingHorokkoStates, sizeof(g_jumpingHorokkoStates)},
    {"DAT/ST28T.BIN", (void *)&g_jumpingHorokkoCooldowns, sizeof(g_jumpingHorokkoCooldowns)},
    {"DAT/ST28T.BIN", (void *)&g_jumpingHorokkoHitFlags, sizeof(g_jumpingHorokkoHitFlags)},
    {"DAT/ST28T.BIN", (void *)&g_jumpingHorokkoStates, sizeof(g_jumpingHorokkoStates)},
    {"DAT/ST2DT.BIN", (void *)&g_jumpingHorokkoCooldowns, sizeof(g_jumpingHorokkoCooldowns)},
    {"DAT/ST2DT.BIN", (void *)&g_jumpingHorokkoHitFlags, sizeof(g_jumpingHorokkoHitFlags)},
    {"DAT/ST2DT.BIN", (void *)&g_jumpingHorokkoStates, sizeof(g_jumpingHorokkoStates)},
    {"DAT/ST2ET.BIN", (void *)&g_jumpingHorokkoCooldowns, sizeof(g_jumpingHorokkoCooldowns)},
    {"DAT/ST2ET.BIN", (void *)&g_jumpingHorokkoHitFlags, sizeof(g_jumpingHorokkoHitFlags)},
    {"DAT/ST2ET.BIN", (void *)&g_jumpingHorokkoStates, sizeof(g_jumpingHorokkoStates)},
    {"DAT/ST40T.BIN", (void *)&g_jumpingHorokkoCooldowns, sizeof(g_jumpingHorokkoCooldowns)},
    {"DAT/ST40T.BIN", (void *)&g_jumpingHorokkoHitFlags, sizeof(g_jumpingHorokkoHitFlags)},
    {"DAT/ST40T.BIN", (void *)&g_jumpingHorokkoStates, sizeof(g_jumpingHorokkoStates)},
    {"DAT/ST41T.BIN", (void *)&g_jumpingHorokkoCooldowns, sizeof(g_jumpingHorokkoCooldowns)},
    {"DAT/ST41T.BIN", (void *)&g_jumpingHorokkoHitFlags, sizeof(g_jumpingHorokkoHitFlags)},
    {"DAT/ST41T.BIN", (void *)&g_jumpingHorokkoStates, sizeof(g_jumpingHorokkoStates)},
    {"DAT/ST42T.BIN", (void *)&g_jumpingHorokkoCooldowns, sizeof(g_jumpingHorokkoCooldowns)},
    {"DAT/ST42T.BIN", (void *)&g_jumpingHorokkoHitFlags, sizeof(g_jumpingHorokkoHitFlags)},
    {"DAT/ST42T.BIN", (void *)&g_jumpingHorokkoStates, sizeof(g_jumpingHorokkoStates)},
    {"DAT/ST4AT.BIN", (void *)&g_jumpingHorokkoCooldowns, sizeof(g_jumpingHorokkoCooldowns)},
    {"DAT/ST4AT.BIN", (void *)&g_jumpingHorokkoHitFlags, sizeof(g_jumpingHorokkoHitFlags)},
    {"DAT/ST4AT.BIN", (void *)&g_jumpingHorokkoStates, sizeof(g_jumpingHorokkoStates)},
    {0},
};
