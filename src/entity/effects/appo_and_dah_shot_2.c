#include "effect_functions.h"
#include "entity.h"
#include "entity_helpers.h"
#include "entity_views.h"
#include "game_functions.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "weapon_functions.h"

extern SceneObjectFunc g_appoAndDahShotStates[];

/* 0x800F90D0 */
void UpdateAppoAndDahShot(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_appoAndDahShotStates[self->state](self);
}
