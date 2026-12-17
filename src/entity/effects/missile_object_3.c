#include "effect_functions.h"
#include "common_model_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "models_misc.h"
#include "machine_gun_shell_casing_states.h"
#include "missile_object_functions.h"
#include "scene_entity_functions.h"
#include "pickup_states.h"
#include "explosion_particles.h"
#include "rotating_ice_blade_functions.h"
#include <INLINE_C.H>
#include "ps1_libc.h"

extern MissileObjectFunc g_missileObjectStates[];

/* 0x800F30C8 */
void UpdateMissileObject(SceneObject *self)
{
    g_missileObjectStates[self->state](self, &self->data.linkedMissile);
}
