#include "bouncing_debris_functions.h"
#include "state_tables.h"

/* 0x80107EC0 in DAT/ST12T.BIN */
ModelFunc g_bouncingDebrisStates[] = {
    BouncingDebris_Init,
    BouncingDebris_TumbleAndFade,
};
