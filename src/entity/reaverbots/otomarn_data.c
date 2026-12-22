#include "collision_shape.h"
#include "effect_functions.h"
#include "otomarn_states.h"
#include "reaverbot_functions.h"
#include "state_tables.h"

void Otomarn_Init(Model *self);
void Otomarn_Emerge(Model *self);
void Otomarn_RunSwimSteps(Model *self);
void Otomarn_RunCarriedSteps(Model *self);
void Otomarn_ExplodeAndDropPickups(Model *self);
void Otomarn_WiggleWhileCarried(Model *self);

/* 0x8010753C in DAT/ST14T.BIN */
ModelFunc g_otomarnStates[] = {
    Otomarn_Init, Otomarn_Emerge, Otomarn_RunSwimSteps, Otomarn_RunCarriedSteps, Otomarn_ExplodeAndDropPickups,
};

/* 0x8010755C in DAT/ST14T.BIN */
ModelFunc g_otomarnCarriedSteps[] = {
    Otomarn_WiggleWhileCarried,
    Otomarn_FlyWhenThrown,
    Otomarn_FallAfterDrop,
};

/* 0x80107574 in DAT/ST14T.BIN */
CollisionCylinder g_otomarnExtraCollisionShapes[1] = {
    { 0, 0, 0, 128, -256, -16 },
};

void Otomarn_Wander(Model *self);
void Otomarn_ChasePlayer(Model *self);
void Otomarn_FlipOverStunned(Model *self);

/* 0x80107550 in DAT/ST14T.BIN */
ModelFunc g_otomarnSwimSteps[] = {
    Otomarn_Wander,
    Otomarn_ChasePlayer,
    Otomarn_FlipOverStunned,
};

/* 0x80107588 in DAT/ST14T.BIN */
signed char g_otomarnTurnRates[4] = {
    48,
    48,
    64,
    64,
};
