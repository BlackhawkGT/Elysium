#include "colors.h"
#include "lock_on_reticle.h"
#include "state_tables.h"

/* 0x8006B0EC */
ReticlePiece g_specialWeaponReticlePieces[8] = {
    { COLOR_NEUTRAL, 0x202020, 168, 176, 4, 12 },  { COLOR_NEUTRAL, 0x202020, 168, 160, 4, 12 },
    { COLOR_NEUTRAL, 0x202020, 168, 176, 20, 28 }, { COLOR_NEUTRAL, 0x202020, 168, 160, 20, 28 },
    { COLOR_NEUTRAL, 0x202020, 168, 176, 36, 44 }, { COLOR_NEUTRAL, 0x202020, 168, 160, 36, 44 },
    { COLOR_NEUTRAL, 0x202020, 168, 176, 52, 60 }, { COLOR_NEUTRAL, 0x202020, 168, 160, 52, 60 },
};
