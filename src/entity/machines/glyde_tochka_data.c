#include "scalar_types.h"
#include "state_tables.h"

void GlydeTochka_PickAttackForVariant(Actor *self);
void GlydeTochka_AimAndLobArcShots(Actor *self);
void GlydeTochka_LeadTargetAndFireBursts(Actor *self);

/* 0x801034D0 in DAT/ST1F01T.BIN */
ActorFunc g_glydeTochkaSteps[] = {
    GlydeTochka_PickAttackForVariant,
    GlydeTochka_AimAndLobArcShots,
    GlydeTochka_LeadTargetAndFireBursts,
};

/* 0x801034AC in DAT/ST1F01T.BIN */
CollisionShape g_glydeTochkaCollisionShape = {
    -32, 32, -160, 0, -32, 32,
};

/* 0x801034B8 in DAT/ST1F01T.BIN */
CollisionCylinder g_glydeTochkaExtraCollisionShapes[1] = {
    { 0, 0, 0, 80, -80, 80 },
};

/* 0x801034DC in DAT/ST1F01T.BIN */
uint8_t g_glydeTochkaStepByVariant[4] = {
    1,
    2,
    0,
    0,
};

void GlydeTochka_Init(Actor *self);
void GlydeTochka_RunStep(Actor *self);
void GlydeTochka_ExplodeAndDropPickups(Actor *self);

/* 0x801034C4 in DAT/ST1F01T.BIN */
ActorFunc g_glydeTochkaStates[] = {
    GlydeTochka_Init,
    GlydeTochka_RunStep,
    GlydeTochka_ExplodeAndDropPickups,
};
