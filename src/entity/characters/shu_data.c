#include "state_tables.h"
#include "collision_shape.h"

void Shu_Carried(Actor *self);
void Shu_FallAfterHit(Actor *self);
void Shu_GetUpAfterLanding(Actor *self);

/* 0x80103868 in DAT/ST1F01T.BIN */
ActorFunc g_shuCarrySteps[] = {
    Shu_Carried,
    Shu_FallAfterHit,
    Shu_GetUpAfterLanding,
};

/* 0x80103670 in DAT/ST1F01T.BIN */
CollisionShape g_shuCollisionShape = { -24, 24, -64, 0, -24, 24 };

/* 0x8010367C in DAT/ST1F01T.BIN */
CollisionCylinder g_shuExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_shu_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_shuCarrySteps, sizeof(g_shuCarrySteps)},
    {"DAT/ST1F01T.BIN", (void *)&g_shuCollisionShape, sizeof(g_shuCollisionShape)},
    {"DAT/ST1F01T.BIN", (void *)&g_shuExtraCollisionShapes, sizeof(g_shuExtraCollisionShapes)},
    {"DAT/ST1F02T.BIN", (void *)&g_shuCarrySteps, sizeof(g_shuCarrySteps)},
    {"DAT/ST1F02T.BIN", (void *)&g_shuCollisionShape, sizeof(g_shuCollisionShape)},
    {"DAT/ST1F02T.BIN", (void *)&g_shuExtraCollisionShapes, sizeof(g_shuExtraCollisionShapes)},
    {"DAT/ST1FT.BIN", (void *)&g_shuCarrySteps, sizeof(g_shuCarrySteps)},
    {"DAT/ST1FT.BIN", (void *)&g_shuCollisionShape, sizeof(g_shuCollisionShape)},
    {"DAT/ST1FT.BIN", (void *)&g_shuExtraCollisionShapes, sizeof(g_shuExtraCollisionShapes)},
    {"DAT/ST3001T.BIN", (void *)&g_shuCarrySteps, sizeof(g_shuCarrySteps)},
    {"DAT/ST3001T.BIN", (void *)&g_shuCollisionShape, sizeof(g_shuCollisionShape)},
    {"DAT/ST3001T.BIN", (void *)&g_shuExtraCollisionShapes, sizeof(g_shuExtraCollisionShapes)},
    {"DAT/ST30T.BIN", (void *)&g_shuCarrySteps, sizeof(g_shuCarrySteps)},
    {"DAT/ST30T.BIN", (void *)&g_shuCollisionShape, sizeof(g_shuCollisionShape)},
    {"DAT/ST30T.BIN", (void *)&g_shuExtraCollisionShapes, sizeof(g_shuExtraCollisionShapes)},
    {"DAT/ST31T.BIN", (void *)&g_shuCarrySteps, sizeof(g_shuCarrySteps)},
    {"DAT/ST31T.BIN", (void *)&g_shuCollisionShape, sizeof(g_shuCollisionShape)},
    {"DAT/ST31T.BIN", (void *)&g_shuExtraCollisionShapes, sizeof(g_shuExtraCollisionShapes)},
    {0},
};
