#include "entity.h"
#include "entity_shadows.h"
#include "flag_names.h"
#include "game_functions.h"
#include "player.h"
#include "sliding_stone_pillar_states.h"
#include "struct_copies.h"

/* 0x800FBAE0 */
void UpdateSlidingStonePillar(Model *self)
{
    ShortVector shadowSpot;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_slidingStonePillarStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        shadowSpot.x = self->position.components.x.parts.units;
        shadowSpot.y = self->position.components.y.parts.units + 768;
        shadowSpot.z = self->position.components.z.parts.units;
        AddShadowAt((struct EntityBody *)self, &shadowSpot.x, 96, 256, 0);
        QueueCollisionProbe(self, 1, -1, 0);
    }
}
