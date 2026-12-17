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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_janfoden_bomb_data[] = {
    {"DAT/ST28T.BIN", (void *)&g_janfodenBombFlightSteps, sizeof(g_janfodenBombFlightSteps)},
    {"DAT/ST28T.BIN", (void *)&g_janfodenBombStates, sizeof(g_janfodenBombStates)},
    {"DAT/ST2FT.BIN", (void *)&g_janfodenBombFlightSteps, sizeof(g_janfodenBombFlightSteps)},
    {"DAT/ST2FT.BIN", (void *)&g_janfodenBombStates, sizeof(g_janfodenBombStates)},
    {0},
};
