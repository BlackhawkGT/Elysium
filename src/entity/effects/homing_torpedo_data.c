#include "state_tables.h"
#include "homing_torpedo_defeat.h"
#include "object_state_dispatch.h"
#include "collision_shape.h"
#include "scalar_types.h"

void HomingTorpedo_RollTowardPlayer(SceneObject *self);

/* 0x801070DC in DAT/ST28T.BIN */
SceneObjectFunc g_homingTorpedoHoverSteps[] = {
    HomingTorpedo_RollTowardPlayer,
};

void HomingTorpedo_Init(SceneObject *self);
void HomingTorpedo_HoverAtPlayerHeight(SceneObject *self);
void HomingTorpedo_RunStep(SceneObject *self);
void HomingTorpedo_HideThenRemove(SceneObject *self);
void HomingTorpedo_HoldUntilThrown(SceneObject *self);
void HomingTorpedo_Fall(SceneObject *self);

/* 0x801070C8 in DAT/ST28T.BIN */
SceneObjectFunc g_homingTorpedoStates[] = {
    HomingTorpedo_Init,   HomingTorpedo_HoverAtPlayerHeight, HomingTorpedo_RunStep,
    HomingTorpedo_Defeat, HomingTorpedo_HideThenRemove,
};

/* 0x801070F0 in DAT/ST28T.BIN */
SceneObjectFunc g_drillBonBombSteps[] = {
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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_homing_torpedo_data[] = {
    {"DAT/ST28T.BIN", (void *)&g_drillBonBombSteps, sizeof(g_drillBonBombSteps)},
    {"DAT/ST28T.BIN", (void *)&g_homingTorpedoCollisionShapes, sizeof(g_homingTorpedoCollisionShapes)},
    {"DAT/ST28T.BIN", (void *)&g_homingTorpedoExtraCollisionShapes, sizeof(g_homingTorpedoExtraCollisionShapes)},
    {"DAT/ST28T.BIN", (void *)&g_homingTorpedoGlowLevels, sizeof(g_homingTorpedoGlowLevels)},
    {"DAT/ST28T.BIN", (void *)&g_homingTorpedoHoverSteps, sizeof(g_homingTorpedoHoverSteps)},
    {"DAT/ST28T.BIN", (void *)&g_homingTorpedoStates, sizeof(g_homingTorpedoStates)},
    {"DAT/ST2FT.BIN", (void *)&g_drillBonBombSteps, sizeof(g_drillBonBombSteps)},
    {"DAT/ST2FT.BIN", (void *)&g_homingTorpedoCollisionShapes, sizeof(g_homingTorpedoCollisionShapes)},
    {"DAT/ST2FT.BIN", (void *)&g_homingTorpedoExtraCollisionShapes, sizeof(g_homingTorpedoExtraCollisionShapes)},
    {"DAT/ST2FT.BIN", (void *)&g_homingTorpedoGlowLevels, sizeof(g_homingTorpedoGlowLevels)},
    {"DAT/ST2FT.BIN", (void *)&g_homingTorpedoHoverSteps, sizeof(g_homingTorpedoHoverSteps)},
    {"DAT/ST2FT.BIN", (void *)&g_homingTorpedoStates, sizeof(g_homingTorpedoStates)},
    {"DAT/ST37T.BIN", (void *)&g_drillBonBombSteps, sizeof(g_drillBonBombSteps)},
    {"DAT/ST37T.BIN", (void *)&g_homingTorpedoCollisionShapes, sizeof(g_homingTorpedoCollisionShapes)},
    {"DAT/ST37T.BIN", (void *)&g_homingTorpedoExtraCollisionShapes, sizeof(g_homingTorpedoExtraCollisionShapes)},
    {"DAT/ST37T.BIN", (void *)&g_homingTorpedoGlowLevels, sizeof(g_homingTorpedoGlowLevels)},
    {"DAT/ST37T.BIN", (void *)&g_homingTorpedoHoverSteps, sizeof(g_homingTorpedoHoverSteps)},
    {"DAT/ST37T.BIN", (void *)&g_homingTorpedoStates, sizeof(g_homingTorpedoStates)},
    {"DAT/ST38T.BIN", (void *)&g_drillBonBombSteps, sizeof(g_drillBonBombSteps)},
    {"DAT/ST38T.BIN", (void *)&g_homingTorpedoCollisionShapes, sizeof(g_homingTorpedoCollisionShapes)},
    {"DAT/ST38T.BIN", (void *)&g_homingTorpedoExtraCollisionShapes, sizeof(g_homingTorpedoExtraCollisionShapes)},
    {"DAT/ST38T.BIN", (void *)&g_homingTorpedoGlowLevels, sizeof(g_homingTorpedoGlowLevels)},
    {"DAT/ST38T.BIN", (void *)&g_homingTorpedoHoverSteps, sizeof(g_homingTorpedoHoverSteps)},
    {"DAT/ST38T.BIN", (void *)&g_homingTorpedoStates, sizeof(g_homingTorpedoStates)},
    {"DAT/ST50T.BIN", (void *)&g_drillBonBombSteps, sizeof(g_drillBonBombSteps)},
    {"DAT/ST50T.BIN", (void *)&g_homingTorpedoCollisionShapes, sizeof(g_homingTorpedoCollisionShapes)},
    {"DAT/ST50T.BIN", (void *)&g_homingTorpedoExtraCollisionShapes, sizeof(g_homingTorpedoExtraCollisionShapes)},
    {"DAT/ST50T.BIN", (void *)&g_homingTorpedoGlowLevels, sizeof(g_homingTorpedoGlowLevels)},
    {"DAT/ST50T.BIN", (void *)&g_homingTorpedoHoverSteps, sizeof(g_homingTorpedoHoverSteps)},
    {"DAT/ST50T.BIN", (void *)&g_homingTorpedoStates, sizeof(g_homingTorpedoStates)},
    {0},
};
