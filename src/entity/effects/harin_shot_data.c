#include "collision_shape.h"
#include "state_tables.h"

/* 0x80101734 in DAT/ST41T.BIN */
CollisionShape g_harinShotCollisionShapes[3] = {
    { -60, 60, -120, 0, -60, 60 },
    { -50, 50, -100, 0, -50, 50 },
    { -50, 50, -100, 0, -50, 50 },
};

void HarinShot_Init(SceneObject *self);
void PlayQuadFramesThenAdvance(SceneObject *object);
void HomingSparkBall_Remove(SceneObject *self);
void HarinShot_FallUntilImpact(SceneObject *self);
void DropToPlayerHeightAndChase(SceneObject *object);
void RiseToPlayerHeightAndChase(SceneObject *object);
void HarinShot_RunVariant(SceneObject *self);

/* 0x80101758 in DAT/ST41T.BIN */
SceneObjectFunc g_harinShotStates[] = {
    HarinShot_Init,
    HarinShot_RunVariant,
    PlayQuadFramesThenAdvance,
    HomingSparkBall_Remove,
};

/* 0x80101768 in DAT/ST41T.BIN */
SceneObjectFunc g_harinShotVariants[] = {
    HarinShot_FallUntilImpact,
    DropToPlayerHeightAndChase,
    RiseToPlayerHeightAndChase,
};
