#include "scalar_types.h"
#include "state_tables.h"

/* 0x80107CCC in DAT/ST12T.BIN */
CollisionShape g_mirumijeeCollisionShape = {
    -16, 16, -32, 0, -40, 40,
};

/* 0x80107CD8 in DAT/ST12T.BIN */
CollisionCylinder g_mirumijeeExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x80107D58 in DAT/ST12T.BIN */
int16_t g_mirumijeeThrowTurns[4] = {
    256,
    384,
    -256,
    -384,
};

/* 0x80107D60 in DAT/ST12T.BIN - nothing reads these numbers. The same table follows the data of many
   enemies */
int16_t g_unusedMirumijeeThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};
