#include "effect_functions.h"
#include "entity.h"
#include "entity_helpers.h"
#include "entity_views.h"
#include "game_functions.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "weapon_functions.h"

extern SceneObjectFunc g_homingSparkBallNinoRuinsStates[];

/* 0x800F546C */
void UpdateHomingSparkBall_NinoRuins(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    g_homingSparkBallNinoRuinsStates[self->state](self);
}
