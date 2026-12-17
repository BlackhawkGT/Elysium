#include "collision_shape.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "mandomantal.h"
#include "state_tables.h"

void Mandomantal_Init(Actor *self);
void Mandomantal_Defeated(Actor *self);

/* 0x800FE250 */
ActorFunc g_mandomantalStates[] = {
    Mandomantal_Init,
    Mandomantal_RunStep,
    Mandomantal_Defeated,
};

void Mandomantal_SwimCalmly(Actor *self);
void Mandomantal_SwimAndRam(Actor *self);

/* 0x800FE25C */
ActorFunc g_mandomantalSteps[2] = {
    Mandomantal_SwimCalmly,
    Mandomantal_SwimAndRam,
};

/* JP 0x800FE264; US 0x800FF5C0 */
int16_t g_unusedMandomantalThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};

/* 0x800FE1EC */
CollisionShape g_mandomantalCollisionShape = { -96, 96, -128, 0, -96, 96 };
