#include "balfura_callbacks.h"
#include "state_tables.h"

void Balfura_FlyAround(Actor *self);
void Balfura_FlyToFixedPoint(Actor *self);

/* 0x80106A48 in DAT/ST14T.BIN */
ActorFunc g_balfuraFlightSteps[] = {
    Balfura_FlyAround,
    Balfura_FlyToFixedPoint,
};
