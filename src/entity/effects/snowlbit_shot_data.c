#include "state_tables.h"

void SnowlbitShot_Init(SceneObject *self);
void SnowlbitShot_RunFlightStep(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);
void SnowlbitShot_FollowParentPart(SceneObject *self);
void SnowlbitShot_SpinAndFly(SceneObject *self);

/* 0x800F2EBC in DAT/ST11T.BIN */
SceneObjectFunc g_snowlbitShotStates[3] = {
    SnowlbitShot_Init,
    SnowlbitShot_RunFlightStep,
    HomingSparkBall_Remove,
};

/* 0x800F2EC8 in DAT/ST11T.BIN */
SceneObjectFunc g_snowlbitShotFlightSteps[2] = {
    SnowlbitShot_FollowParentPart,
    SnowlbitShot_SpinAndFly,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_snowlbit_shot_data[] = {
    {"DAT/ST1001T.BIN", (void *)&g_snowlbitShotFlightSteps, sizeof(g_snowlbitShotFlightSteps)},
    {"DAT/ST1001T.BIN", (void *)&g_snowlbitShotStates, sizeof(g_snowlbitShotStates)},
    {"DAT/ST10T.BIN", (void *)&g_snowlbitShotFlightSteps, sizeof(g_snowlbitShotFlightSteps)},
    {"DAT/ST10T.BIN", (void *)&g_snowlbitShotStates, sizeof(g_snowlbitShotStates)},
    {"DAT/ST1101T.BIN", (void *)&g_snowlbitShotFlightSteps, sizeof(g_snowlbitShotFlightSteps)},
    {"DAT/ST1101T.BIN", (void *)&g_snowlbitShotStates, sizeof(g_snowlbitShotStates)},
    {"DAT/ST11T.BIN", (void *)&g_snowlbitShotFlightSteps, sizeof(g_snowlbitShotFlightSteps)},
    {"DAT/ST11T.BIN", (void *)&g_snowlbitShotStates, sizeof(g_snowlbitShotStates)},
    {"DAT/ST2FT.BIN", (void *)&g_snowlbitShotFlightSteps, sizeof(g_snowlbitShotFlightSteps)},
    {"DAT/ST2FT.BIN", (void *)&g_snowlbitShotStates, sizeof(g_snowlbitShotStates)},
    {0},
};
