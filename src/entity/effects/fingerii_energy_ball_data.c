#include "fingerii_energy_ball.h"
#include "state_tables.h"
#include "collision_shape.h"
#include "scalar_types.h"

void FingeriiEnergyBall_HomeInOnPlayer(SceneObject *self);

/* 0x800EF6FC in DAT/ST00T.BIN */
SceneObjectFunc g_fingeriiEnergyBallVariantUpdates[] = {
    FingeriiEnergyBall_HomeInOnPlayer,
    FingeriiEnergyBall_HomeInOnPlayer,
};

/* 0x800EF704 in DAT/ST00T.BIN */
CollisionShape g_fingeriiEnergyBallCollisionShapes[2] = {
    { -56, 56, -56, 56, -56, 56 },
    { -56, 56, -56, 56, -56, 56 },
};

/* 0x800EF71C in DAT/ST00T.BIN */
int16_t g_fingeriiEnergyBallSizes[2] = {
    80,
    80,
};

/* 0x800EF720 in DAT/ST00T.BIN */
uint32_t g_fingeriiEnergyBallTextureCoords[2] = {
    0x30304060,
    0x3030C060,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_fingerii_energy_ball_data[] = {
    {"DAT/ST00T.BIN", (void *)&g_fingeriiEnergyBallCollisionShapes, sizeof(g_fingeriiEnergyBallCollisionShapes)},
    {"DAT/ST00T.BIN", (void *)&g_fingeriiEnergyBallSizes, sizeof(g_fingeriiEnergyBallSizes)},
    {"DAT/ST00T.BIN", (void *)&g_fingeriiEnergyBallTextureCoords, sizeof(g_fingeriiEnergyBallTextureCoords)},
    {"DAT/ST00T.BIN", (void *)&g_fingeriiEnergyBallVariantUpdates, sizeof(g_fingeriiEnergyBallVariantUpdates)},
    {"DAT/ST0FT.BIN", (void *)&g_fingeriiEnergyBallCollisionShapes, sizeof(g_fingeriiEnergyBallCollisionShapes)},
    {"DAT/ST0FT.BIN", (void *)&g_fingeriiEnergyBallSizes, sizeof(g_fingeriiEnergyBallSizes)},
    {"DAT/ST0FT.BIN", (void *)&g_fingeriiEnergyBallTextureCoords, sizeof(g_fingeriiEnergyBallTextureCoords)},
    {"DAT/ST0FT.BIN", (void *)&g_fingeriiEnergyBallVariantUpdates, sizeof(g_fingeriiEnergyBallVariantUpdates)},
    {"DAT/ST22T.BIN", (void *)&g_fingeriiEnergyBallCollisionShapes, sizeof(g_fingeriiEnergyBallCollisionShapes)},
    {"DAT/ST22T.BIN", (void *)&g_fingeriiEnergyBallSizes, sizeof(g_fingeriiEnergyBallSizes)},
    {"DAT/ST22T.BIN", (void *)&g_fingeriiEnergyBallTextureCoords, sizeof(g_fingeriiEnergyBallTextureCoords)},
    {"DAT/ST22T.BIN", (void *)&g_fingeriiEnergyBallVariantUpdates, sizeof(g_fingeriiEnergyBallVariantUpdates)},
    {"DAT/ST2ET.BIN", (void *)&g_fingeriiEnergyBallCollisionShapes, sizeof(g_fingeriiEnergyBallCollisionShapes)},
    {"DAT/ST2ET.BIN", (void *)&g_fingeriiEnergyBallSizes, sizeof(g_fingeriiEnergyBallSizes)},
    {"DAT/ST2ET.BIN", (void *)&g_fingeriiEnergyBallTextureCoords, sizeof(g_fingeriiEnergyBallTextureCoords)},
    {"DAT/ST2ET.BIN", (void *)&g_fingeriiEnergyBallVariantUpdates, sizeof(g_fingeriiEnergyBallVariantUpdates)},
    {"DAT/ST41T.BIN", (void *)&g_fingeriiEnergyBallCollisionShapes, sizeof(g_fingeriiEnergyBallCollisionShapes)},
    {"DAT/ST41T.BIN", (void *)&g_fingeriiEnergyBallSizes, sizeof(g_fingeriiEnergyBallSizes)},
    {"DAT/ST41T.BIN", (void *)&g_fingeriiEnergyBallTextureCoords, sizeof(g_fingeriiEnergyBallTextureCoords)},
    {"DAT/ST41T.BIN", (void *)&g_fingeriiEnergyBallVariantUpdates, sizeof(g_fingeriiEnergyBallVariantUpdates)},
    {"DAT/ST42T.BIN", (void *)&g_fingeriiEnergyBallCollisionShapes, sizeof(g_fingeriiEnergyBallCollisionShapes)},
    {"DAT/ST42T.BIN", (void *)&g_fingeriiEnergyBallSizes, sizeof(g_fingeriiEnergyBallSizes)},
    {"DAT/ST42T.BIN", (void *)&g_fingeriiEnergyBallTextureCoords, sizeof(g_fingeriiEnergyBallTextureCoords)},
    {"DAT/ST42T.BIN", (void *)&g_fingeriiEnergyBallVariantUpdates, sizeof(g_fingeriiEnergyBallVariantUpdates)},
    {"DAT/ST4DT.BIN", (void *)&g_fingeriiEnergyBallCollisionShapes, sizeof(g_fingeriiEnergyBallCollisionShapes)},
    {"DAT/ST4DT.BIN", (void *)&g_fingeriiEnergyBallSizes, sizeof(g_fingeriiEnergyBallSizes)},
    {"DAT/ST4DT.BIN", (void *)&g_fingeriiEnergyBallTextureCoords, sizeof(g_fingeriiEnergyBallTextureCoords)},
    {"DAT/ST4DT.BIN", (void *)&g_fingeriiEnergyBallVariantUpdates, sizeof(g_fingeriiEnergyBallVariantUpdates)},
    {"DAT/ST4ET.BIN", (void *)&g_fingeriiEnergyBallCollisionShapes, sizeof(g_fingeriiEnergyBallCollisionShapes)},
    {"DAT/ST4ET.BIN", (void *)&g_fingeriiEnergyBallSizes, sizeof(g_fingeriiEnergyBallSizes)},
    {"DAT/ST4ET.BIN", (void *)&g_fingeriiEnergyBallTextureCoords, sizeof(g_fingeriiEnergyBallTextureCoords)},
    {"DAT/ST4ET.BIN", (void *)&g_fingeriiEnergyBallVariantUpdates, sizeof(g_fingeriiEnergyBallVariantUpdates)},
    {"DAT/ST4FT.BIN", (void *)&g_fingeriiEnergyBallCollisionShapes, sizeof(g_fingeriiEnergyBallCollisionShapes)},
    {"DAT/ST4FT.BIN", (void *)&g_fingeriiEnergyBallSizes, sizeof(g_fingeriiEnergyBallSizes)},
    {"DAT/ST4FT.BIN", (void *)&g_fingeriiEnergyBallTextureCoords, sizeof(g_fingeriiEnergyBallTextureCoords)},
    {"DAT/ST4FT.BIN", (void *)&g_fingeriiEnergyBallVariantUpdates, sizeof(g_fingeriiEnergyBallVariantUpdates)},
    {0},
};
