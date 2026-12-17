#include "boss_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "klaymoor_ring_points.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"

extern SceneObjectFunc g_harinShotStates[];

/* 0x800F6050 */
void UpdateHarinShot(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_harinShotStates[self->state](self);
}
