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
