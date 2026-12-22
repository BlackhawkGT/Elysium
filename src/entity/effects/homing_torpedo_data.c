#include "collision_shape.h"
#include "homing_torpedo_defeat.h"
#include "object_state_dispatch.h"
#include "scalar_types.h"
#include "state_tables.h"

void HomingTorpedo_RollTowardPlayer(SceneObject *self);

/* 0x801070DC in DAT/ST28T.BIN */
SceneObjectFunc g_homingTorpedoHoverSteps[] = {
    HomingTorpedo_RollTowardPlayer,
};

void HomingTorpedo_Init(SceneObject *self);
void HomingTorpedo_HoverAtPlayerHeight(SceneObject *self);
void HomingTorpedo_RunCarriedStep(SceneObject *self);
void HomingTorpedo_HideThenRemove(SceneObject *self);
void HomingTorpedo_HoldUntilThrown(SceneObject *self);
void HomingTorpedo_Fall(SceneObject *self);

/* 0x801070C8 in DAT/ST28T.BIN */
SceneObjectFunc g_homingTorpedoStates[] = {
    HomingTorpedo_Init,   HomingTorpedo_HoverAtPlayerHeight, HomingTorpedo_RunCarriedStep,
    HomingTorpedo_Defeat, HomingTorpedo_HideThenRemove,
};

/* 0x801070F0 in DAT/ST28T.BIN */
SceneObjectFunc g_homingTorpedoCarriedSteps[] = {
    HomingTorpedo_HoldUntilThrown,
    HomingTorpedo_Fall,
};

/* 0x801070B0 in DAT/ST28T.BIN */
CollisionShape g_homingTorpedoCollisionShapes[1] = {
    { -16, 16, -16, 16, -120, 104 },
};

/* 0x801070BC in DAT/ST28T.BIN */
CollisionCylinder g_homingTorpedoExtraCollisionShapes[1] = {
    { 0, 0, 0, 96, -192, 0 },
};

/* 0x801070E0 in DAT/ST28T.BIN */
int16_t g_homingTorpedoGlowLevels[8] = {
    0, 1, 2, 3, 3, 3, 2, 1,
};
