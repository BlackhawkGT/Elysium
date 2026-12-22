#include "collision_shape.h"
#include "roll_bridge_scenes.h"
#include "state_tables.h"

void Roll_SulphurBottomScene_Variant0(Actor *self, EventScene *scene);

/* 0x800F55E8 */
ActorSceneFunc g_rollSulphurBottomSceneVariants[] = {
    Roll_SulphurBottomScene_Variant0,
};

/* 0x800ED93C */
CollisionShape g_rollFlutterBridgeSceneCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F55EC */
CollisionShape g_rollSulphurBottomSceneCollisionShape = { -32, 32, -160, 0, -32, 32 };
