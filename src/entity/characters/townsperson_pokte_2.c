#include "entity.h"
#include "game_functions.h"
#include "townsperson_route_branch.h"

/* 0x800EA658 */
void Townsperson_TakeRandomRouteBranch(Actor *self)
{
    PickRandomRouteBranch(self);
    ENTITY_RESET_PHASE(self);
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
}
