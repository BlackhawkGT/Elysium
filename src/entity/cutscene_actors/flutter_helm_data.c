#include "collision_shape.h"
#include "state_tables.h"

/* 0x800EDB68 */
CollisionShape g_flutterHelmStage39CollisionShape = { -32, 32, -32, 32, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_cutscene_actors_flutter_helm_data[] = {
    {"DAT/ST3901T.BIN", (void *)&g_flutterHelmStage39CollisionShape, sizeof(g_flutterHelmStage39CollisionShape)},
    {"DAT/ST39T.BIN", (void *)&g_flutterHelmStage39CollisionShape, sizeof(g_flutterHelmStage39CollisionShape)},
    {0},
};
