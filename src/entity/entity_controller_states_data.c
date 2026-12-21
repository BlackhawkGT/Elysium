#include "collision_shape.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x801013C4 in DAT/ST41T.BIN */
CollisionShape g_defenseAreaCrumblingFloorCollisionShape = { -256, 256, -64, 0, -256, 256 };

/* 0x801013D0 in DAT/ST41T.BIN */
CollisionShape g_defenseAreaCrumblingFloorKind1CollisionShape = { -60, 60, -64, 0, -60, 60 };

/* 0x801013DC in DAT/ST41T.BIN */
uint8_t g_defenseAreaCrumblingFloorModels[4] = {
    0,
    7,
    6,
    0,
};

/* 0x801013E0 in DAT/ST41T.BIN */
uint8_t g_defenseAreaCrumblingFloorKindModels[8] = {
    0, 1, 2, 3, 4, 5, 6, 0,
};
