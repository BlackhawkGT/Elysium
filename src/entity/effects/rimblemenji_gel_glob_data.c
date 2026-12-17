#include "object_state_dispatch.h"
#include "state_tables.h"
#include "collision_shape.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_rimblemenji_gel_glob_data[] = {
    {"DAT/ST2FT.BIN", (void *)&g_rimblemenjiGelGlobCollisionShape, sizeof(g_rimblemenjiGelGlobCollisionShape)},
    {"DAT/ST2FT.BIN", (void *)&g_rimblemenjiGelGlobStates, sizeof(g_rimblemenjiGelGlobStates)},
    {"DAT/ST58T.BIN", (void *)&g_rimblemenjiGelGlobCollisionShape, sizeof(g_rimblemenjiGelGlobCollisionShape)},
    {"DAT/ST58T.BIN", (void *)&g_rimblemenjiGelGlobStates, sizeof(g_rimblemenjiGelGlobStates)},
    {0},
};
