#include "state_tables.h"
#include "scalar_types.h"

void Horokko_Init(Actor *self);
void Horokko_RiseFromGround(Actor *self);
void Horokko_Fight(Actor *self);
void Horokko_RunCarriedSteps(Actor *self);
void Horokko_ExplodeAndDropPickups(Actor *self);
void Horokko_SinkIntoGround(Actor *self);

/* 0x800F0BB0 in DAT/ST0DT.BIN */
ActorFunc g_horokkoStates[] = {
    Horokko_Init,
    Horokko_RiseFromGround,
    Horokko_Fight,
    Horokko_RunCarriedSteps,
    Horokko_ExplodeAndDropPickups,
    Horokko_SinkIntoGround,
};

/* 0x800F0B74 in DAT/ST0DT.BIN */
CollisionCylinder g_horokkoExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x800F0B80 */
uint8_t g_unusedHorokkoBytes[16] = {
    30, 45, 30, 15, 30, 1, 15, 30, 15, 30, 1, 30, 30, 15, 45, 30,
};

/* 0x800F0BC8 in DAT/ST0DT.BIN */
uint32_t g_horokkoHitFlags[8] = {
    0, 0, 0, 0x1000, 0x6000, 0, 0, 0,
};

/* 0x800F0BE8 in DAT/ST0DT.BIN */
uint8_t g_horokkoModelVariants[8] = {
    2, 1, 0, 4, 3, 5, 0, 0,
};

/* 0x800F0BF0 */
uint8_t g_unusedHorokkoZeroBytes[4] = {
    0,
    0,
    0,
    0,
};

/* 0x800F0BF4 in DAT/ST0DT.BIN */
uint8_t g_horokkoStartModes[4] = {
    0,
    0,
    0,
    0,
};

/* 0x800F0C70 in DAT/ST0DT.BIN */
uint8_t g_horokkoModeSteps[4] = {
    1,
    7,
    9,
    1,
};
