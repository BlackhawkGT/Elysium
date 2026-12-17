#include "collision_shape.h"
#include "state_tables.h"

/* 0x800FB548 in DAT/ST26T.BIN */
CollisionShape g_flameSprayCollisionShape = { -16, 16, -16, 0, -16, 16 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_flame_spray_data[] = {
    {"DAT/ST26T.BIN", (void *)&g_flameSprayCollisionShape, sizeof(g_flameSprayCollisionShape)},
    {"DAT/ST27T.BIN", (void *)&g_flameSprayCollisionShape, sizeof(g_flameSprayCollisionShape)},
    {"DAT/ST28T.BIN", (void *)&g_flameSprayCollisionShape, sizeof(g_flameSprayCollisionShape)},
    {"DAT/ST2DT.BIN", (void *)&g_flameSprayCollisionShape, sizeof(g_flameSprayCollisionShape)},
    {"DAT/ST3302T.BIN", (void *)&g_flameSprayCollisionShape, sizeof(g_flameSprayCollisionShape)},
    {"DAT/ST33T.BIN", (void *)&g_flameSprayCollisionShape, sizeof(g_flameSprayCollisionShape)},
    {"DAT/ST34T.BIN", (void *)&g_flameSprayCollisionShape, sizeof(g_flameSprayCollisionShape)},
    {"DAT/ST36T.BIN", (void *)&g_flameSprayCollisionShape, sizeof(g_flameSprayCollisionShape)},
    {"DAT/ST38T.BIN", (void *)&g_flameSprayCollisionShape, sizeof(g_flameSprayCollisionShape)},
    {"DAT/ST45T.BIN", (void *)&g_flameSprayCollisionShape, sizeof(g_flameSprayCollisionShape)},
    {"DAT/ST4BT.BIN", (void *)&g_flameSprayCollisionShape, sizeof(g_flameSprayCollisionShape)},
    {"DAT/ST4DT.BIN", (void *)&g_flameSprayCollisionShape, sizeof(g_flameSprayCollisionShape)},
    {"DAT/ST4ET.BIN", (void *)&g_flameSprayCollisionShape, sizeof(g_flameSprayCollisionShape)},
    {0},
};
