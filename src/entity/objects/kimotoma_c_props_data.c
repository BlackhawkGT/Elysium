#include "callback_adapters.h"
#include "collision_shape.h"
#include "effect_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "kimotoma_c_prop_steps.h"
#include "scalar_types.h"
#include "state_tables.h"

void KimotomaCProps_StartLiftSteps(Model *self);
void KimotomaCProps_WaitForLift(Model *self);
void KimotomaCProps_HeldByPlayer(Model *self);
void StageProps_Explode(Model *self);

/* 0x800F3E9C */
ModelFunc g_kimotomaCPropsLiftSteps[] = {
    KimotomaCProps_StartLiftSteps, KimotomaCProps_WaitForLift, KimotomaCProps_HeldByPlayer,
    FallStagePropUntilHit,         StageProps_Explode,
};

void KimotomaCProps_Init(Model *self);
void KimotomaCProps_RunVariant(Model *self);

/* 0x800F3E84 */
ModelFunc g_kimotomaCPropsStates[2] = {
    KimotomaCProps_Init,
    KimotomaCProps_RunVariant,
};

/* 0x800F3E8C */
uint8_t g_kimotomaCPropsUnusedModels[4] = {
    0,
    1,
    2,
    3,
};

/* 0x800F3E60 */
CollisionShape g_kimotomaCPropsCollisionShape[2] = {
    { -16, 16, -16, 16, -16, 16 },
    { 0, 0, -88, 88, -48, 0 },
};

/* 0x800F3E78 */
CollisionCylinder g_kimotomaCPropsExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -160, 64 },
};

void KimotomaCProps_RunLiftableSteps(Model *self);

/* 0x800F3E90 */
ModelFunc g_kimotomaCPropsVariants[] = {
    DoNothing,
    DoNothing,
    KimotomaCProps_RunLiftableSteps,
};
