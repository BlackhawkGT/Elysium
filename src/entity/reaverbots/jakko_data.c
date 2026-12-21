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
