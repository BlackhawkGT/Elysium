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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_horokko_3_data[] = {
    {"DAT/ST0DT.BIN", (void *)&g_horokkoExtraCollisionShapes, sizeof(g_horokkoExtraCollisionShapes)},
    {"DAT/ST0DT.BIN", (void *)&g_horokkoHitFlags, sizeof(g_horokkoHitFlags)},
    {"DAT/ST0DT.BIN", (void *)&g_horokkoModeSteps, sizeof(g_horokkoModeSteps)},
    {"DAT/ST0DT.BIN", (void *)&g_horokkoModelVariants, sizeof(g_horokkoModelVariants)},
    {"DAT/ST0DT.BIN", (void *)&g_horokkoStartModes, sizeof(g_horokkoStartModes)},
    {"DAT/ST0DT.BIN", (void *)&g_horokkoStates, sizeof(g_horokkoStates)},
    {"DAT/ST0DT.BIN", (void *)&g_unusedHorokkoBytes, sizeof(g_unusedHorokkoBytes)},
    {"DAT/ST0DT.BIN", (void *)&g_unusedHorokkoZeroBytes, sizeof(g_unusedHorokkoZeroBytes)},
    {"DAT/ST0E01T.BIN", (void *)&g_horokkoExtraCollisionShapes, sizeof(g_horokkoExtraCollisionShapes)},
    {"DAT/ST0E01T.BIN", (void *)&g_horokkoHitFlags, sizeof(g_horokkoHitFlags)},
    {"DAT/ST0E01T.BIN", (void *)&g_horokkoModeSteps, sizeof(g_horokkoModeSteps)},
    {"DAT/ST0E01T.BIN", (void *)&g_horokkoModelVariants, sizeof(g_horokkoModelVariants)},
    {"DAT/ST0E01T.BIN", (void *)&g_horokkoStartModes, sizeof(g_horokkoStartModes)},
    {"DAT/ST0E01T.BIN", (void *)&g_horokkoStates, sizeof(g_horokkoStates)},
    {"DAT/ST0E01T.BIN", (void *)&g_unusedHorokkoBytes, sizeof(g_unusedHorokkoBytes)},
    {"DAT/ST0E01T.BIN", (void *)&g_unusedHorokkoZeroBytes, sizeof(g_unusedHorokkoZeroBytes)},
    {"DAT/ST0E02T.BIN", (void *)&g_horokkoExtraCollisionShapes, sizeof(g_horokkoExtraCollisionShapes)},
    {"DAT/ST0E02T.BIN", (void *)&g_horokkoHitFlags, sizeof(g_horokkoHitFlags)},
    {"DAT/ST0E02T.BIN", (void *)&g_horokkoModeSteps, sizeof(g_horokkoModeSteps)},
    {"DAT/ST0E02T.BIN", (void *)&g_horokkoModelVariants, sizeof(g_horokkoModelVariants)},
    {"DAT/ST0E02T.BIN", (void *)&g_horokkoStartModes, sizeof(g_horokkoStartModes)},
    {"DAT/ST0E02T.BIN", (void *)&g_horokkoStates, sizeof(g_horokkoStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_unusedHorokkoBytes, sizeof(g_unusedHorokkoBytes)},
    {"DAT/ST0E02T.BIN", (void *)&g_unusedHorokkoZeroBytes, sizeof(g_unusedHorokkoZeroBytes)},
    {"DAT/ST0ET.BIN", (void *)&g_horokkoExtraCollisionShapes, sizeof(g_horokkoExtraCollisionShapes)},
    {"DAT/ST0ET.BIN", (void *)&g_horokkoHitFlags, sizeof(g_horokkoHitFlags)},
    {"DAT/ST0ET.BIN", (void *)&g_horokkoModeSteps, sizeof(g_horokkoModeSteps)},
    {"DAT/ST0ET.BIN", (void *)&g_horokkoModelVariants, sizeof(g_horokkoModelVariants)},
    {"DAT/ST0ET.BIN", (void *)&g_horokkoStartModes, sizeof(g_horokkoStartModes)},
    {"DAT/ST0ET.BIN", (void *)&g_horokkoStates, sizeof(g_horokkoStates)},
    {"DAT/ST0ET.BIN", (void *)&g_unusedHorokkoBytes, sizeof(g_unusedHorokkoBytes)},
    {"DAT/ST0ET.BIN", (void *)&g_unusedHorokkoZeroBytes, sizeof(g_unusedHorokkoZeroBytes)},
    {"DAT/ST1001T.BIN", (void *)&g_horokkoExtraCollisionShapes, sizeof(g_horokkoExtraCollisionShapes)},
    {"DAT/ST1001T.BIN", (void *)&g_horokkoHitFlags, sizeof(g_horokkoHitFlags)},
    {"DAT/ST1001T.BIN", (void *)&g_horokkoModeSteps, sizeof(g_horokkoModeSteps)},
    {"DAT/ST1001T.BIN", (void *)&g_horokkoModelVariants, sizeof(g_horokkoModelVariants)},
    {"DAT/ST1001T.BIN", (void *)&g_horokkoStartModes, sizeof(g_horokkoStartModes)},
    {"DAT/ST1001T.BIN", (void *)&g_horokkoStates, sizeof(g_horokkoStates)},
    {"DAT/ST1001T.BIN", (void *)&g_unusedHorokkoBytes, sizeof(g_unusedHorokkoBytes)},
    {"DAT/ST1001T.BIN", (void *)&g_unusedHorokkoZeroBytes, sizeof(g_unusedHorokkoZeroBytes)},
    {"DAT/ST10T.BIN", (void *)&g_horokkoExtraCollisionShapes, sizeof(g_horokkoExtraCollisionShapes)},
    {"DAT/ST10T.BIN", (void *)&g_horokkoHitFlags, sizeof(g_horokkoHitFlags)},
    {"DAT/ST10T.BIN", (void *)&g_horokkoModeSteps, sizeof(g_horokkoModeSteps)},
    {"DAT/ST10T.BIN", (void *)&g_horokkoModelVariants, sizeof(g_horokkoModelVariants)},
    {"DAT/ST10T.BIN", (void *)&g_horokkoStartModes, sizeof(g_horokkoStartModes)},
    {"DAT/ST10T.BIN", (void *)&g_horokkoStates, sizeof(g_horokkoStates)},
    {"DAT/ST10T.BIN", (void *)&g_unusedHorokkoBytes, sizeof(g_unusedHorokkoBytes)},
    {"DAT/ST10T.BIN", (void *)&g_unusedHorokkoZeroBytes, sizeof(g_unusedHorokkoZeroBytes)},
    {"DAT/ST1D01T.BIN", (void *)&g_horokkoExtraCollisionShapes, sizeof(g_horokkoExtraCollisionShapes)},
    {"DAT/ST1D01T.BIN", (void *)&g_horokkoHitFlags, sizeof(g_horokkoHitFlags)},
    {"DAT/ST1D01T.BIN", (void *)&g_horokkoModeSteps, sizeof(g_horokkoModeSteps)},
    {"DAT/ST1D01T.BIN", (void *)&g_horokkoModelVariants, sizeof(g_horokkoModelVariants)},
    {"DAT/ST1D01T.BIN", (void *)&g_horokkoStartModes, sizeof(g_horokkoStartModes)},
    {"DAT/ST1D01T.BIN", (void *)&g_horokkoStates, sizeof(g_horokkoStates)},
    {"DAT/ST1D01T.BIN", (void *)&g_unusedHorokkoBytes, sizeof(g_unusedHorokkoBytes)},
    {"DAT/ST1D01T.BIN", (void *)&g_unusedHorokkoZeroBytes, sizeof(g_unusedHorokkoZeroBytes)},
    {"DAT/ST1DT.BIN", (void *)&g_horokkoExtraCollisionShapes, sizeof(g_horokkoExtraCollisionShapes)},
    {"DAT/ST1DT.BIN", (void *)&g_horokkoHitFlags, sizeof(g_horokkoHitFlags)},
    {"DAT/ST1DT.BIN", (void *)&g_horokkoModeSteps, sizeof(g_horokkoModeSteps)},
    {"DAT/ST1DT.BIN", (void *)&g_horokkoModelVariants, sizeof(g_horokkoModelVariants)},
    {"DAT/ST1DT.BIN", (void *)&g_horokkoStartModes, sizeof(g_horokkoStartModes)},
    {"DAT/ST1DT.BIN", (void *)&g_horokkoStates, sizeof(g_horokkoStates)},
    {"DAT/ST1DT.BIN", (void *)&g_unusedHorokkoBytes, sizeof(g_unusedHorokkoBytes)},
    {"DAT/ST1DT.BIN", (void *)&g_unusedHorokkoZeroBytes, sizeof(g_unusedHorokkoZeroBytes)},
    {"DAT/ST22T.BIN", (void *)&g_horokkoExtraCollisionShapes, sizeof(g_horokkoExtraCollisionShapes)},
    {"DAT/ST22T.BIN", (void *)&g_horokkoHitFlags, sizeof(g_horokkoHitFlags)},
    {"DAT/ST22T.BIN", (void *)&g_horokkoModeSteps, sizeof(g_horokkoModeSteps)},
    {"DAT/ST22T.BIN", (void *)&g_horokkoModelVariants, sizeof(g_horokkoModelVariants)},
    {"DAT/ST22T.BIN", (void *)&g_horokkoStartModes, sizeof(g_horokkoStartModes)},
    {"DAT/ST22T.BIN", (void *)&g_horokkoStates, sizeof(g_horokkoStates)},
    {"DAT/ST22T.BIN", (void *)&g_unusedHorokkoBytes, sizeof(g_unusedHorokkoBytes)},
    {"DAT/ST22T.BIN", (void *)&g_unusedHorokkoZeroBytes, sizeof(g_unusedHorokkoZeroBytes)},
    {"DAT/ST2FT.BIN", (void *)&g_horokkoExtraCollisionShapes, sizeof(g_horokkoExtraCollisionShapes)},
    {"DAT/ST2FT.BIN", (void *)&g_horokkoHitFlags, sizeof(g_horokkoHitFlags)},
    {"DAT/ST2FT.BIN", (void *)&g_horokkoModeSteps, sizeof(g_horokkoModeSteps)},
    {"DAT/ST2FT.BIN", (void *)&g_horokkoModelVariants, sizeof(g_horokkoModelVariants)},
    {"DAT/ST2FT.BIN", (void *)&g_horokkoStartModes, sizeof(g_horokkoStartModes)},
    {"DAT/ST2FT.BIN", (void *)&g_horokkoStates, sizeof(g_horokkoStates)},
    {"DAT/ST2FT.BIN", (void *)&g_unusedHorokkoBytes, sizeof(g_unusedHorokkoBytes)},
    {"DAT/ST2FT.BIN", (void *)&g_unusedHorokkoZeroBytes, sizeof(g_unusedHorokkoZeroBytes)},
    {0},
};
