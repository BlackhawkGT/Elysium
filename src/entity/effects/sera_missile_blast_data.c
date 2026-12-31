#include "collision_shape.h"
#include "state_tables.h"

/* 0x801012A8 */
CollisionShape g_seraMissileBlastCollisionShape = { -64, 64, -64, 64, -64, 64 };

/* 0x801012B4 */
signed char g_seraMissileBlastParticleFrames[32] = {
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0,
};

void SeraMissileBlast_Init(SceneObject *self);
void SeraMissileBlast_ExpandAndPushPlayer(SceneObject *self);

/* 0x801012D4 */
SceneObjectFunc g_seraMissileBlastStates[] = {
    SeraMissileBlast_Init,
    SeraMissileBlast_ExpandAndPushPlayer,
};

/* 0x801012DC */
uint32_t g_pulseColors[6] = {
    0x5F, 0x5F, 0x5F, 0x5F, 0x5F, 0,
};
