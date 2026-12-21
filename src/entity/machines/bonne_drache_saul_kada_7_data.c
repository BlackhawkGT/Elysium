#include "state_tables.h"

void BonneDrache_Kimotoma_Init(Model *self);
void BonneDrache_Kimotoma_RunVariant(Model *self);

/* 0x801013C8 in DAT/ST3C01T.BIN */
ModelFunc g_bonneDracheKimotomaStates[] = {
    BonneDrache_Kimotoma_Init,
    BonneDrache_Kimotoma_RunVariant,
};
