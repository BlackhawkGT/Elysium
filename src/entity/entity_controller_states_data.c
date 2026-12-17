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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_entity_controller_states_data[] = {
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaCrumblingFloorCollisionShape, sizeof(g_defenseAreaCrumblingFloorCollisionShape)},
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaCrumblingFloorKind1CollisionShape, sizeof(g_defenseAreaCrumblingFloorKind1CollisionShape)},
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaCrumblingFloorKindModels, sizeof(g_defenseAreaCrumblingFloorKindModels)},
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaCrumblingFloorModels, sizeof(g_defenseAreaCrumblingFloorModels)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaCrumblingFloorCollisionShape, sizeof(g_defenseAreaCrumblingFloorCollisionShape)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaCrumblingFloorKind1CollisionShape, sizeof(g_defenseAreaCrumblingFloorKind1CollisionShape)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaCrumblingFloorKindModels, sizeof(g_defenseAreaCrumblingFloorKindModels)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaCrumblingFloorModels, sizeof(g_defenseAreaCrumblingFloorModels)},
    {0},
};
