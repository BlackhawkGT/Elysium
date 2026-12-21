#include "effect_functions.h"
#include "otomarn_states.h"
#include "reaverbot_functions.h"
#include "state_tables.h"
#include "collision_shape.h"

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
