#include "state_tables.h"
#include "object_state_dispatch.h"

void JanfodenBomb_Fly(SceneObject *self);

/* 0x80107088 in DAT/ST28T.BIN */
SceneObjectFunc g_janfodenBombFlightSteps[] = {
    JanfodenBomb_Fly,
};

void JanfodenBomb_Init(SceneObject *self);
void JanfodenBomb_RunFlightSteps(SceneObject *self);
void JanfodenBomb_Defeat(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);

/* 0x80107078 in DAT/ST28T.BIN */
SceneObjectFunc g_janfodenBombStates[] = {
    JanfodenBomb_Init,
    JanfodenBomb_RunFlightSteps,
    JanfodenBomb_Defeat,
    HomingSparkBall_Remove,
};
