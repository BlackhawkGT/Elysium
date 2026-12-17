#include "balfura_callbacks.h"
#include "state_tables.h"

void Balfura_FlyAround(Actor *self);
void Balfura_FlyToFixedPoint(Actor *self);

/* 0x80106A48 in DAT/ST14T.BIN */
ActorFunc g_balfuraFlightSteps[] = {
    Balfura_FlyAround,
    Balfura_FlyToFixedPoint,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_balfura_data[] = {
    {"DAT/ST14T.BIN", (void *)&g_balfuraFlightSteps, sizeof(g_balfuraFlightSteps)},
    {"DAT/ST43T.BIN", (void *)&g_balfuraFlightSteps, sizeof(g_balfuraFlightSteps)},
    {0},
};
