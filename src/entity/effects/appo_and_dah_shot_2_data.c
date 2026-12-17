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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_appo_and_dah_shot_2_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_appoAndDahShotStates, sizeof(g_appoAndDahShotStates)},
    {"DAT/ST1F02T.BIN", (void *)&g_appoAndDahShotStates, sizeof(g_appoAndDahShotStates)},
    {"DAT/ST1FT.BIN", (void *)&g_appoAndDahShotStates, sizeof(g_appoAndDahShotStates)},
    {0},
};
