#include "collision_shape.h"
#include "state_tables.h"

/* 0x80107444 */
CollisionShape g_birdbotNinoRoofSceneVariant2CollisionShape = { -24, 24, -64, 0, -24, 24 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_birdbot_pilot_data[] = {
    {"DAT/ST1802T.BIN", (void *)&g_birdbotNinoRoofSceneVariant2CollisionShape, sizeof(g_birdbotNinoRoofSceneVariant2CollisionShape)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofSceneVariant2CollisionShape, sizeof(g_birdbotNinoRoofSceneVariant2CollisionShape)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofSceneVariant2CollisionShape, sizeof(g_birdbotNinoRoofSceneVariant2CollisionShape)},
    {0},
};
