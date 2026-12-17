#include "handler_tables.h"
#include "state_tables.h"
#include "collision_shape.h"

void KtoxAirship_Stage02_FlyForwardOnCue(Model *self, void *data, EventScene *scene);

/* 0x800F1508 */
ModelDataSceneFunc g_ktoxAirshipStage02Scenes[] = {
    KtoxAirship_Stage02_FlyForwardOnCue,
};

/* 0x800F14FC */
CollisionShape g_ktoxAirshipStage02CollisionShape = { -8, 8, -8, 8, -8, 8 };

/* 0x800F5874 */
CollisionShape g_ktoxAirshipStage3ACollisionShape = { -32, 32, -32, 32, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_cutscene_actors_ktox_airship_data[] = {
    {"DAT/ST02T.BIN", (void *)&g_ktoxAirshipStage02CollisionShape, sizeof(g_ktoxAirshipStage02CollisionShape)},
    {"DAT/ST02T.BIN", (void *)&g_ktoxAirshipStage02Scenes, sizeof(g_ktoxAirshipStage02Scenes)},
    {"DAT/ST3AT.BIN", (void *)&g_ktoxAirshipStage3ACollisionShape, sizeof(g_ktoxAirshipStage3ACollisionShape)},
    {0},
};
