#include "collision_shape.h"
#include "object_state_dispatch.h"
#include "state_tables.h"

void RimblemenjiGelGlob_Init(SceneObject *self);
void RimblemenjiGelGlob_FallAndLand(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);

/* 0x80103BBC in DAT/ST2FT.BIN */
SceneObjectFunc g_rimblemenjiGelGlobStates[] = {
    RimblemenjiGelGlob_Init,
    RimblemenjiGelGlob_FallAndLand,
    HomingSparkBall_Remove,
};

/* 0x80103BC8 in DAT/ST2FT.BIN */
CollisionShape g_rimblemenjiGelGlobCollisionShape = { -1, 1, -64, 64, -1, 1 };
