#include "sera_circling_orb.h"
#include "state_tables.h"

/* 0x800FB614 */
SeraCirclingOrbStateFunc g_seraCirclingOrbStates[] = {
    SeraCirclingOrb_Init,
    SeraCirclingOrb_OrbitAndBrighten,
    SeraCirclingOrb_FlyAtPlayer,
    SeraCirclingOrb_FadeOut,
};
