#include "state_tables.h"
#include "scalar_types.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glyde_tochka_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_glydeTochkaCollisionShape, sizeof(g_glydeTochkaCollisionShape)},
    {"DAT/ST1F01T.BIN", (void *)&g_glydeTochkaExtraCollisionShapes, sizeof(g_glydeTochkaExtraCollisionShapes)},
    {"DAT/ST1F01T.BIN", (void *)&g_glydeTochkaStepByVariant, sizeof(g_glydeTochkaStepByVariant)},
    {"DAT/ST1F01T.BIN", (void *)&g_glydeTochkaSteps, sizeof(g_glydeTochkaSteps)},
    {"DAT/ST1F02T.BIN", (void *)&g_glydeTochkaCollisionShape, sizeof(g_glydeTochkaCollisionShape)},
    {"DAT/ST1F02T.BIN", (void *)&g_glydeTochkaExtraCollisionShapes, sizeof(g_glydeTochkaExtraCollisionShapes)},
    {"DAT/ST1F02T.BIN", (void *)&g_glydeTochkaStepByVariant, sizeof(g_glydeTochkaStepByVariant)},
    {"DAT/ST1F02T.BIN", (void *)&g_glydeTochkaSteps, sizeof(g_glydeTochkaSteps)},
    {"DAT/ST1FT.BIN", (void *)&g_glydeTochkaCollisionShape, sizeof(g_glydeTochkaCollisionShape)},
    {"DAT/ST1FT.BIN", (void *)&g_glydeTochkaExtraCollisionShapes, sizeof(g_glydeTochkaExtraCollisionShapes)},
    {"DAT/ST1FT.BIN", (void *)&g_glydeTochkaStepByVariant, sizeof(g_glydeTochkaStepByVariant)},
    {"DAT/ST1FT.BIN", (void *)&g_glydeTochkaSteps, sizeof(g_glydeTochkaSteps)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeTochkaCollisionShape, sizeof(g_glydeTochkaCollisionShape)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeTochkaExtraCollisionShapes, sizeof(g_glydeTochkaExtraCollisionShapes)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeTochkaStepByVariant, sizeof(g_glydeTochkaStepByVariant)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeTochkaSteps, sizeof(g_glydeTochkaSteps)},
    {"DAT/ST30T.BIN", (void *)&g_glydeTochkaCollisionShape, sizeof(g_glydeTochkaCollisionShape)},
    {"DAT/ST30T.BIN", (void *)&g_glydeTochkaExtraCollisionShapes, sizeof(g_glydeTochkaExtraCollisionShapes)},
    {"DAT/ST30T.BIN", (void *)&g_glydeTochkaStepByVariant, sizeof(g_glydeTochkaStepByVariant)},
    {"DAT/ST30T.BIN", (void *)&g_glydeTochkaSteps, sizeof(g_glydeTochkaSteps)},
    {0},
};
