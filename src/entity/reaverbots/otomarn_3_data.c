#include "state_tables.h"

void Otomarn_Wander(Model *self);
void Otomarn_ChasePlayer(Model *self);
void Otomarn_FlipOverStunned(Model *self);

/* 0x80107550 in DAT/ST14T.BIN */
ModelFunc g_otomarnSwimSteps[] = {
    Otomarn_Wander,
    Otomarn_ChasePlayer,
    Otomarn_FlipOverStunned,
};

/* 0x80107588 in DAT/ST14T.BIN */
signed char g_otomarnTurnRates[4] = {
    48,
    48,
    64,
    64,
};
