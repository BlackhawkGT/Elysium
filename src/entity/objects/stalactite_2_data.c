#include "state_tables.h"

void Stalactite_ShakeWhenHit(Model *self);
void Stalactite_ShakeAndFall(Model *self);

/* 0x80100EAC */
ModelFunc g_stalactiteSteps[] = {
    Stalactite_ShakeWhenHit,
    Stalactite_ShakeAndFall,
};
