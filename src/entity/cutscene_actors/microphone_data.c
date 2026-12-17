#include "collision_shape.h"
#include "state_tables.h"

/* 0x800F150C */
CollisionShape g_microphoneStage02CollisionShape = { -8, 8, -8, 8, -8, 8 };

/* 0x800F61A4 */
CollisionShape g_microphoneStage03CollisionShape[1] = {
    { -8, 8, -32, 16, -8, 8 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_cutscene_actors_microphone_data[] = {
    {"DAT/ST02T.BIN", (void *)&g_microphoneStage02CollisionShape, sizeof(g_microphoneStage02CollisionShape)},
    {"DAT/ST03T.BIN", (void *)&g_microphoneStage03CollisionShape, sizeof(g_microphoneStage03CollisionShape)},
    {0},
};
