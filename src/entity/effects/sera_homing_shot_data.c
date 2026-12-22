#include "scene_objects.h"
#include "sera_homing_shot_update.h"
#include "state_tables.h"

int SeraHomingShot_Init(SceneObject *self, HomingShotData *data);
int SeraHomingShot_HomeOnPlayer(SceneObject *self, HomingShotData *data);

/* 0x800FB630 */
SeraHomingShotStateFunc g_seraHomingShotStates[2] = {
    SeraHomingShot_Init,
    SeraHomingShot_HomeOnPlayer,
};

/* 0x800FB624 */
CollisionShape g_seraHomingShotCollisionShape = { -32, 32, -32, 32, -32, 32 };
