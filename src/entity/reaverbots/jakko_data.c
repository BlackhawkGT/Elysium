#include "reaverbot_functions.h"
#include "state_tables.h"
#include "scalar_types.h"

void Jakko_MandaRuins_Init(Actor *self);
void Jakko_MandaRuins_Rise(Actor *self);
void Jakko_MandaRuins_Attack(Actor *self);
void Jakko_MandaRuins_RunCarriedSteps(Actor *self);

/* 0x8010764C in DAT/ST12T.BIN */
ActorFunc g_jakkoMandaRuinsStates[] = {
    Jakko_MandaRuins_Init, Jakko_MandaRuins_Rise, Jakko_MandaRuins_Attack, Jakko_MandaRuins_RunCarriedSteps, Jakko_Die,
};

/* 0x800FD38C in DAT/ST0E01T.BIN */
uint16_t g_jakkoCircleTimes[8] = {
    300, 150, 180, 150, 150, 180, 150, 300,
};

/* 0x80107638 in DAT/ST12T.BIN */
CollisionCylinder g_jakkoMandaRuinsExtraCollisionShapes[1] = {
    { 0, 0, 0, 128, -256, 256 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_jakko_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_jakkoCircleTimes, sizeof(g_jakkoCircleTimes)},
    {"DAT/ST0E02T.BIN", (void *)&g_jakkoCircleTimes, sizeof(g_jakkoCircleTimes)},
    {"DAT/ST0ET.BIN", (void *)&g_jakkoCircleTimes, sizeof(g_jakkoCircleTimes)},
    {"DAT/ST1001T.BIN", (void *)&g_jakkoCircleTimes, sizeof(g_jakkoCircleTimes)},
    {"DAT/ST10T.BIN", (void *)&g_jakkoCircleTimes, sizeof(g_jakkoCircleTimes)},
    {"DAT/ST12T.BIN", (void *)&g_jakkoMandaRuinsExtraCollisionShapes, sizeof(g_jakkoMandaRuinsExtraCollisionShapes)},
    {"DAT/ST12T.BIN", (void *)&g_jakkoMandaRuinsStates, sizeof(g_jakkoMandaRuinsStates)},
    {"DAT/ST14T.BIN", (void *)&g_jakkoMandaRuinsExtraCollisionShapes, sizeof(g_jakkoMandaRuinsExtraCollisionShapes)},
    {"DAT/ST14T.BIN", (void *)&g_jakkoMandaRuinsStates, sizeof(g_jakkoMandaRuinsStates)},
    {"DAT/ST22T.BIN", (void *)&g_jakkoCircleTimes, sizeof(g_jakkoCircleTimes)},
    {0},
};
