#include "entity.h"
#include "map_cell_list.h"
#include "retained_actor_map_helpers.h"
#include "game_functions.h"

/* 0x800F3A88 */
int GetActorMapAndLinkedFlags(Actor *self)
{
    ActorLinkedFlagsWork *work;
    ShortVector position;
    int flags;
    short index;

    work = (ActorLinkedFlagsWork *)&self->data;
    flags = (((work->flags | *work->flagsSource) & 0x100000) != 0) << 1;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    index = ListMapCellsAroundPoint(&position.x) - 1;
    while (index != -1) {
        if ((*(short *)g_collisionCellList[index] & 0xC000) == 0x8000) {
            flags |= 1;
        }
        index--;
    }
    return flags;
}

/* 0x800EF0FC */
int UpdateActorMapContactFlags(Actor *self)
{
    ActorMapContactWork *work;
    int collision;

    work = (ActorMapContactWork *)&self->data;
    work->collisionFlags = 0;
    if (TestEntityMapCollision(self) < 0) {
        self->mapCollision = collision = MoveEntityWithMapCollision((EntityBody *)self);
        if (collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if (collision & COLLISION_WALL_X) {
            work->collisionFlags |= 1;
        }
        if (collision & COLLISION_WALL_Z) {
            work->collisionFlags |= 2;
        }
    }
    return 0;
}
