#include "collision_shape.h"
#include "handler_tables.h"
#include "state_tables.h"

void KtoxAirship_Stage02_FlyForwardOnCue(Model *self, void *data, EventScene *scene);

/* 0x800F1508 */
ModelDataSceneFunc g_ktoxAirshipStage02Scenes[] = {
    KtoxAirship_Stage02_FlyForwardOnCue,
};

/* 0x800F14FC */
CollisionShape g_ktoxAirshipStage02CollisionShape = { -8, 8, -8, 8, -8, 8 };

/* 0x800F5874 */
CollisionShape g_ktoxAirshipStage3ACollisionShape = { -32, 32, -32, 32, -32, 32 };
