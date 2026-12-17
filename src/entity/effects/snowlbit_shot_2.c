#include "effect_functions.h"
#include "entity.h"
#include "entity_helpers.h"
#include "game_functions.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "entity_state_dispatch.h"

extern SceneObjectFunc g_snowlbitShotStates[];

/* 0x800F1DB0 */
void UpdateSnowlbitShot(SceneObject *self)
{
    ENTITY_HANDLER(self, g_snowlbitShotStates, state)(self);
}
