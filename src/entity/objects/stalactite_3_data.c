#include "state_tables.h"
#include "scalar_types.h"

void Stalactite_BounceThenShatter(Model *self);

/* 0x800F6978 in DAT/ST3302T.BIN */
ModelFunc g_stalactiteVariant1Steps[] = {
    Stalactite_BounceThenShatter,
};

/* 0x800F6970 */
uint32_t g_stalactiteHitRadii[2] = {
    96,
    16,
};
