#include "effect_functions.h"
#include "entity.h"
#include "entity_helpers.h"
#include "entity_views.h"
#include "game_functions.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "weapon_functions.h"

extern SceneObjectFunc g_wojigaironShotFlyingStates[];

/* 0x800F7D0C */
void WojigaironShot_RunFlyingStates(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_wojigaironShotFlyingStates[self->state](self);
}

extern SceneObjectFunc g_wojigaironShotImpactTrailStates[];

/* 0x800F7F14 */
void WojigaironShot_RunImpactTrailStates(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_wojigaironShotImpactTrailStates[self->state](self);
}
