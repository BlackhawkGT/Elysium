#include "gas_cloud_states.h"
#include "state_tables.h"

int GasCloud_Init(SceneObject *self, GasCloudData *data);
int GasCloud_DriftAndSpread(SceneObject *self, GasCloudData *data);

/* 0x800FB524 in DAT/ST48T.BIN */
GasCloudStateFunc g_gasCloudStates[] = {
    GasCloud_Init,
    GasCloud_DriftAndSpread,
};

/* 0x80106E40 in DAT/ST14T.BIN */
CollisionShape g_gasCloudCollisionShape = { -8, 8, -8, 8, -8, 8 };
