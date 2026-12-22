#include "collision_shape.h"
#include "fingerii_energy_ball.h"
#include "scalar_types.h"
#include "state_tables.h"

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
