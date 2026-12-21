#include "appo_and_dah_shot_states.h"
#include "state_tables.h"

void AppoAndDahShot_Init(SceneObject *self);
void AppoAndDahShot_Fly(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);

/* 0x801038E4 in DAT/ST1F01T.BIN */
SceneObjectFunc g_appoAndDahShotStates[] = {
    AppoAndDahShot_Init,
    AppoAndDahShot_Fly,
    HomingSparkBall_Remove,
};
