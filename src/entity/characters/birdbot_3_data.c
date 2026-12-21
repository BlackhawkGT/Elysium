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
