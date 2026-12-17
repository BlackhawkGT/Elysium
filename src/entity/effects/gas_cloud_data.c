#include "gas_cloud_states.h"
#include "state_tables.h"

int GasCloud_Init(SceneObject *self, GasCloudData *data);
int GasCloud_DriftAndSpread(SceneObject *self, GasCloudData *data);

/* 0x800FB524 in DAT/ST48T.BIN */
GasCloudStateFunc g_gasCloudStates[] = {
    GasCloud_Init,
    GasCloud_DriftAndSpread,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_gas_cloud_data[] = {
    {"DAT/ST14T.BIN", (void *)&g_gasCloudStates, sizeof(g_gasCloudStates)},
    {"DAT/ST43T.BIN", (void *)&g_gasCloudStates, sizeof(g_gasCloudStates)},
    {"DAT/ST48T.BIN", (void *)&g_gasCloudStates, sizeof(g_gasCloudStates)},
    {0},
};
