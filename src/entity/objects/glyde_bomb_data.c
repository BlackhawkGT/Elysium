#include "collision_shape.h"
#include "entity_pool_updates.h"
#include "game_functions.h"
#include "glyde_bomb.h"
#include "scene_entity_functions.h"
#include "state_tables.h"

void GlydeBomb_Init(Model *self);
void GlydeBomb_RunDroppedSteps(Model *self);

/* 0x80104F70 in DAT/ST15T.BIN */
ModelFunc g_glydeBombStates[] = {
    GlydeBomb_Init,    GlydeBomb_RunDroppedSteps, GlydeBomb_CarriedOrThrown, GlydeBomb_WaitForReleaseSignal,
    GlydeBomb_Explode,
};

/* 0x80104F58 in DAT/ST15T.BIN */
CollisionShape g_glydeBombCollisionShape = { -20, 20, -20, 20, -20, 20 };

/* 0x80104F64 in DAT/ST15T.BIN */
CollisionCylinder g_glydeBombExtraCollisionShapes[1] = {
    { 0, 0, 0, 48, -160, 64 },
};

void GlydeBomb_BounceToRest(Model *self);
void GlydeBomb_RestAndStartFuse(Model *self);

/* 0x80104F84 in DAT/ST15T.BIN */
ModelFunc g_glydeBombDroppedSteps[] = {
    GlydeBomb_BounceToRest,
    GlydeBomb_RestAndStartFuse,
};
