#include "reaverbot_functions.h"
#include "state_tables.h"
#include "scalar_types.h"

void Koni_HeldByPlayer(Actor *self);

/* 0x800FB390 in DAT/ST26T.BIN */
ActorFunc g_koniLiftedPhases[] = {
    Koni_HeldByPlayer,
    Koni_FlyAfterThrow,
};

/* 0x800FB33C in DAT/ST26T.BIN */
CollisionShape g_koniCollisionShape = {
    -80, 80, -192, 0, -80, 80,
};

/* 0x800FB348 in DAT/ST26T.BIN */
CollisionCylinder g_koniExtraCollisionShapes[1] = {
    { 0, 0, 0, 80, -80, 80 },
};

/* 0x800FB3B8 in DAT/ST26T.BIN */
uint16_t g_koniFleeAngles[8] = {
    1024, 512, 256, 128, 65408, 65280, 65024, 64512,
};

/* 0x800FB3E0 in DAT/ST26T.BIN */
uint16_t g_koniWanderAngles[16] = {
    512, 256, 128, 384, 65024, 65280, 65408, 65152, 512, 256, 128, 384, 65024, 65280, 65408, 65152,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_koni_data[] = {
    {"DAT/ST26T.BIN", (void *)&g_koniCollisionShape, sizeof(g_koniCollisionShape)},
    {"DAT/ST26T.BIN", (void *)&g_koniExtraCollisionShapes, sizeof(g_koniExtraCollisionShapes)},
    {"DAT/ST26T.BIN", (void *)&g_koniFleeAngles, sizeof(g_koniFleeAngles)},
    {"DAT/ST26T.BIN", (void *)&g_koniLiftedPhases, sizeof(g_koniLiftedPhases)},
    {"DAT/ST26T.BIN", (void *)&g_koniWanderAngles, sizeof(g_koniWanderAngles)},
    {"DAT/ST27T.BIN", (void *)&g_koniCollisionShape, sizeof(g_koniCollisionShape)},
    {"DAT/ST27T.BIN", (void *)&g_koniExtraCollisionShapes, sizeof(g_koniExtraCollisionShapes)},
    {"DAT/ST27T.BIN", (void *)&g_koniFleeAngles, sizeof(g_koniFleeAngles)},
    {"DAT/ST27T.BIN", (void *)&g_koniLiftedPhases, sizeof(g_koniLiftedPhases)},
    {"DAT/ST27T.BIN", (void *)&g_koniWanderAngles, sizeof(g_koniWanderAngles)},
    {"DAT/ST34T.BIN", (void *)&g_koniCollisionShape, sizeof(g_koniCollisionShape)},
    {"DAT/ST34T.BIN", (void *)&g_koniExtraCollisionShapes, sizeof(g_koniExtraCollisionShapes)},
    {"DAT/ST34T.BIN", (void *)&g_koniFleeAngles, sizeof(g_koniFleeAngles)},
    {"DAT/ST34T.BIN", (void *)&g_koniLiftedPhases, sizeof(g_koniLiftedPhases)},
    {"DAT/ST34T.BIN", (void *)&g_koniWanderAngles, sizeof(g_koniWanderAngles)},
    {0},
};
