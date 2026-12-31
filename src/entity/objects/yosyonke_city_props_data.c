#include "collision_shape.h"
#include "effect_functions.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "stage_prop_functions.h"
#include "state_tables.h"
#include "yosyonke_prop_drawing.h"

/* 0x800F2AD0 */
LineSegment g_yosyonkeCityPropStrokes[22] = {
    { -11, -89, -45, -360 },  { 11, -89, 45, -360 },  { -28, -84, -135, -405 }, { 28, -84, 135, -405 },
    { -50, -75, -192, -288 }, { 50, -75, 192, -288 }, { -64, -64, -384, -384 }, { 64, -64, 384, -384 },
    { -75, -50, -288, -192 }, { 75, -50, 288, -192 }, { -84, -28, -405, -135 }, { 84, -28, 405, -135 },
    { -89, -11, -360, -45 },  { 89, -11, 360, -45 },  { -89, 11, -360, 45 },    { 89, 11, 360, 45 },
    { -84, 28, -405, 135 },   { 84, 28, 405, 135 },   { -75, 50, -288, 192 },   { 75, 50, 288, 192 },
    { -64, 64, -384, 384 },   { 64, 64, 384, 384 },
};

/* 0x800F2B80 */
uint32_t g_yosyonkeCityPropFogColors[8][3] = {
    { 0xa0e0e0, 0x98d8d8, 0x90d0d0 }, { 0xa0ffff, 0x98ffff, 0x90ffff }, { 0xa4ecec, 0x9eecec, 0x98ecec },
    { 0xa8d8d8, 0xa4d8d8, 0xa0d8d8 }, { 0xacc4c4, 0xaac4c4, 0xa8c4c4 }, { 0xaebaba, 0xacbaba, 0xacbaba },
    { 0xb0b0b0, 0xb0b0b0, 0xb0b0b0 }, { 0xb0b0b0, 0xb0b0b0, 0xb0b0b0 },
};

/* 0x800F2BE0 */
uint8_t g_yosyonkeCityPropBarFaces[8][4] = {
    { 0, 4, 1, 5 }, { 6, 2, 5, 1 },  { 2, 6, 3, 7 },   { 4, 0, 7, 3 },
    { 4, 8, 5, 9 }, { 10, 6, 9, 5 }, { 6, 10, 7, 11 }, { 8, 4, 11, 7 },
};

/* 0x800F2C00 */
uint8_t g_yosyonkeCityPropBarEndFace[4] = {
    8,
    11,
    9,
    10,
};

void YosyonkeCityProps_Init(Model *self);
void YosyonkeCityProps_RunVariant(Model *self);

/* 0x800F2C34 */
ModelFunc g_yosyonkeCityPropsStates[] = {
    YosyonkeCityProps_Init,
    YosyonkeCityProps_RunVariant,
    RemoveModelState,
};

/* 0x800F2C04 */
CollisionShape g_yosyonkeCityLiftablePropCollisionShape = { -24, 24, -24, 24, -24, 24 };

/* 0x800F2C10 */
CollisionCylinder g_yosyonkeCityLiftablePropExtraCollisionShapes[1] = {
    { 0, 0, 0, 128, -256, -16 },
};

/* 0x800F2C1C */
CollisionShape g_yosyonkeCityExaminablePropCollisionShape = { -16, 16, -16, 0, -16, 16 };

/* 0x800F2C28 */
CollisionCylinder g_yosyonkeCityExaminablePropExtraCollisionShapes[1] = {
    { 0, 0, 0, 16, -64, 64 },
};
