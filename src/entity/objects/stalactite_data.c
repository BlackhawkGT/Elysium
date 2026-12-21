#include "effect_functions.h"
#include "entity_state_dispatch.h"
#include "game_functions.h"
#include "state_tables.h"
#include "collision_shape.h"

void Stalactite_Variant1_Init(Model *self);
void Stalactite_Variant1_RunStep(Model *self);

/* 0x800F6964 in DAT/ST3302T.BIN */
ModelFunc g_stalactiteVariant1States[] = {
    Stalactite_Variant1_Init,
    Stalactite_Variant1_RunStep,
    RemoveModelState,
};

void Stalactite_Init(Model *self);
void Stalactite_RunStep(Model *self);

/* 0x80100EA0 */
ModelFunc g_stalactiteStates[] = {
    Stalactite_Init,
    Stalactite_RunStep,
    RemoveModelState,
};

/* 0x800F6958 */
CollisionShape g_stalactiteCollisionShape = { -32, 32, -160, 0, -32, 32 };
