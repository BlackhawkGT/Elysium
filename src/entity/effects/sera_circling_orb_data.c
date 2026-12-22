#include "collision_shape.h"
#include "sera_circling_orb.h"
#include "state_tables.h"

/* 0x800FB608 */
CollisionShape g_seraCirclingOrbCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x800FB614 */
SeraCirclingOrbStateFunc g_seraCirclingOrbStates[] = {
    SeraCirclingOrb_Init,
    SeraCirclingOrb_OrbitAndBrighten,
    SeraCirclingOrb_FlyAtPlayer,
    SeraCirclingOrb_FadeOut,
};
