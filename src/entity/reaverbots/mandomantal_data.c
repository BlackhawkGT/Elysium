#include "collision_shape.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "mandomantal.h"
#include "mandomantal_route.h"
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

/* 0x800FE1F8 */
MandomantalRoutePoint g_mandomantalRoutePoints[11] = {
    { 0, 0, 1, { 1, 7, 0 } },         { 0, 3072, 1, { 2, 10, 0 } },     { 2416, 3088, 0, { 3, 0, 0 } },
    { 3024, 1056, 1, { 4, 8, 0 } },   { -1488, -2320, 1, { 5, 7, 0 } }, { -3440, -1280, 0, { 6, 0, 0 } },
    { -3584, 1152, 0, { 7, 0, 0 } },  { -2144, 2720, 1, { 8, 1, 0 } },  { 2560, -400, 1, { 9, 4, 0 } },
    { 2960, -2832, 0, { 10, 0, 0 } }, { 144, -3136, 1, { 0, 4, 0 } },
};
