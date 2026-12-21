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
