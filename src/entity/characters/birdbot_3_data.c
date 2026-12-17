#include "game_globals.h"
#include "collision_shape.h"
#include "scalar_types.h"

/* 0x801074E4 in DAT/ST18T.BIN */
int16_t g_birdbotNinoRoofSceneTurns0[6] = {
    -512, -512, -512, -512, 0, 0,
};

/* 0x801074F0 in DAT/ST18T.BIN */
int16_t g_birdbotNinoRoofSceneTurns1[6] = {
    768, 768, 768, 768, 0, 0,
};

/* 0x801074FC in DAT/ST1802T.BIN */
int16_t *g_birdbotNinoRoofSceneTurnLists[2] = {
    g_birdbotNinoRoofSceneTurns0,
    g_birdbotNinoRoofSceneTurns1,
};

/* 0x801074D8 */
CollisionShape g_birdbotNinoRoofSceneVariant3CollisionShape = { -24, 24, -64, 0, -24, 24 };

/* 0x8010750C */
uint8_t g_birdbotNinoRoofSceneVariant3Models[8] = { 0, 1, 2, 3, 0, 0, 0, 0 };

/* 0x80107514 */
uint8_t g_birdbotNinoRoofSceneVariant3Animations[4] = {
    8,
    9,
    9,
    7,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_birdbot_3_data[] = {
    {"DAT/ST1802T.BIN", (void *)&g_birdbotNinoRoofSceneTurnLists, sizeof(g_birdbotNinoRoofSceneTurnLists)},
    {"DAT/ST1802T.BIN", (void *)&g_birdbotNinoRoofSceneTurns0, sizeof(g_birdbotNinoRoofSceneTurns0)},
    {"DAT/ST1802T.BIN", (void *)&g_birdbotNinoRoofSceneTurns1, sizeof(g_birdbotNinoRoofSceneTurns1)},
    {"DAT/ST1802T.BIN", (void *)&g_birdbotNinoRoofSceneVariant3Animations, sizeof(g_birdbotNinoRoofSceneVariant3Animations)},
    {"DAT/ST1802T.BIN", (void *)&g_birdbotNinoRoofSceneVariant3CollisionShape, sizeof(g_birdbotNinoRoofSceneVariant3CollisionShape)},
    {"DAT/ST1802T.BIN", (void *)&g_birdbotNinoRoofSceneVariant3Models, sizeof(g_birdbotNinoRoofSceneVariant3Models)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofSceneTurnLists, sizeof(g_birdbotNinoRoofSceneTurnLists)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofSceneTurns0, sizeof(g_birdbotNinoRoofSceneTurns0)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofSceneTurns1, sizeof(g_birdbotNinoRoofSceneTurns1)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofSceneVariant3Animations, sizeof(g_birdbotNinoRoofSceneVariant3Animations)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofSceneVariant3CollisionShape, sizeof(g_birdbotNinoRoofSceneVariant3CollisionShape)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofSceneVariant3Models, sizeof(g_birdbotNinoRoofSceneVariant3Models)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofSceneTurnLists, sizeof(g_birdbotNinoRoofSceneTurnLists)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofSceneTurns0, sizeof(g_birdbotNinoRoofSceneTurns0)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofSceneTurns1, sizeof(g_birdbotNinoRoofSceneTurns1)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofSceneVariant3Animations, sizeof(g_birdbotNinoRoofSceneVariant3Animations)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofSceneVariant3CollisionShape, sizeof(g_birdbotNinoRoofSceneVariant3CollisionShape)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofSceneVariant3Models, sizeof(g_birdbotNinoRoofSceneVariant3Models)},
    {0},
};
