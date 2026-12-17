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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_mirumijee_2_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_mirumijeeCollisionShape, sizeof(g_mirumijeeCollisionShape)},
    {"DAT/ST12T.BIN", (void *)&g_mirumijeeExtraCollisionShapes, sizeof(g_mirumijeeExtraCollisionShapes)},
    {"DAT/ST12T.BIN", (void *)&g_mirumijeeThrowTurns, sizeof(g_mirumijeeThrowTurns)},
    {"DAT/ST12T.BIN", (void *)&g_unusedMirumijeeThrowData, sizeof(g_unusedMirumijeeThrowData)},
    {"DAT/ST36T.BIN", (void *)&g_mirumijeeCollisionShape, sizeof(g_mirumijeeCollisionShape)},
    {"DAT/ST36T.BIN", (void *)&g_mirumijeeExtraCollisionShapes, sizeof(g_mirumijeeExtraCollisionShapes)},
    {"DAT/ST36T.BIN", (void *)&g_mirumijeeThrowTurns, sizeof(g_mirumijeeThrowTurns)},
    {"DAT/ST36T.BIN", (void *)&g_unusedMirumijeeThrowData, sizeof(g_unusedMirumijeeThrowData)},
    {"DAT/ST4DT.BIN", (void *)&g_mirumijeeCollisionShape, sizeof(g_mirumijeeCollisionShape)},
    {"DAT/ST4DT.BIN", (void *)&g_mirumijeeExtraCollisionShapes, sizeof(g_mirumijeeExtraCollisionShapes)},
    {"DAT/ST4DT.BIN", (void *)&g_mirumijeeThrowTurns, sizeof(g_mirumijeeThrowTurns)},
    {"DAT/ST4DT.BIN", (void *)&g_unusedMirumijeeThrowData, sizeof(g_unusedMirumijeeThrowData)},
    {"DAT/ST4ET.BIN", (void *)&g_mirumijeeCollisionShape, sizeof(g_mirumijeeCollisionShape)},
    {"DAT/ST4ET.BIN", (void *)&g_mirumijeeExtraCollisionShapes, sizeof(g_mirumijeeExtraCollisionShapes)},
    {"DAT/ST4ET.BIN", (void *)&g_mirumijeeThrowTurns, sizeof(g_mirumijeeThrowTurns)},
    {"DAT/ST4ET.BIN", (void *)&g_unusedMirumijeeThrowData, sizeof(g_unusedMirumijeeThrowData)},
    {"DAT/ST55T.BIN", (void *)&g_mirumijeeCollisionShape, sizeof(g_mirumijeeCollisionShape)},
    {"DAT/ST55T.BIN", (void *)&g_mirumijeeExtraCollisionShapes, sizeof(g_mirumijeeExtraCollisionShapes)},
    {"DAT/ST55T.BIN", (void *)&g_mirumijeeThrowTurns, sizeof(g_mirumijeeThrowTurns)},
    {"DAT/ST55T.BIN", (void *)&g_unusedMirumijeeThrowData, sizeof(g_unusedMirumijeeThrowData)},
    {0},
};
