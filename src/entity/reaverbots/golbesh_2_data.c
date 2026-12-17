#include "scalar_types.h"
#include "state_tables.h"

/* 0x801076A0 in DAT/ST12T.BIN */
CollisionCylinder g_golbeshExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_golbesh_2_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_golbeshExtraCollisionShapes, sizeof(g_golbeshExtraCollisionShapes)},
    {"DAT/ST13T.BIN", (void *)&g_golbeshExtraCollisionShapes, sizeof(g_golbeshExtraCollisionShapes)},
    {"DAT/ST14T.BIN", (void *)&g_golbeshExtraCollisionShapes, sizeof(g_golbeshExtraCollisionShapes)},
    {"DAT/ST26T.BIN", (void *)&g_golbeshExtraCollisionShapes, sizeof(g_golbeshExtraCollisionShapes)},
    {"DAT/ST2DT.BIN", (void *)&g_golbeshExtraCollisionShapes, sizeof(g_golbeshExtraCollisionShapes)},
    {"DAT/ST2ET.BIN", (void *)&g_golbeshExtraCollisionShapes, sizeof(g_golbeshExtraCollisionShapes)},
    {"DAT/ST34T.BIN", (void *)&g_golbeshExtraCollisionShapes, sizeof(g_golbeshExtraCollisionShapes)},
    {"DAT/ST36T.BIN", (void *)&g_golbeshExtraCollisionShapes, sizeof(g_golbeshExtraCollisionShapes)},
    {"DAT/ST38T.BIN", (void *)&g_golbeshExtraCollisionShapes, sizeof(g_golbeshExtraCollisionShapes)},
    {"DAT/ST4DT.BIN", (void *)&g_golbeshExtraCollisionShapes, sizeof(g_golbeshExtraCollisionShapes)},
    {"DAT/ST4ET.BIN", (void *)&g_golbeshExtraCollisionShapes, sizeof(g_golbeshExtraCollisionShapes)},
    {"DAT/ST50T.BIN", (void *)&g_golbeshExtraCollisionShapes, sizeof(g_golbeshExtraCollisionShapes)},
    {"DAT/ST55T.BIN", (void *)&g_golbeshExtraCollisionShapes, sizeof(g_golbeshExtraCollisionShapes)},
    {0},
};
