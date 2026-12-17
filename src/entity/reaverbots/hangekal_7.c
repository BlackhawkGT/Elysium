#include "angles.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "hangekal.h"
#include "scalar_types.h"

/* 0x800F2028 */
void Hangekal_MoveWithWallBounce(Actor *self, HangekalData *data)
{
    short heading;
    if (((self->entityCollision & COLLISION_WALL) != 0) && ((data->status & HANGEKAL_BOUNCES_OFF_WALLS) != 0)) {
        ReflectAnglesOnCollision(&self->rotation, self->entityCollision);
        data->status = data->status & ~HANGEKAL_BOUNCES_OFF_WALLS;
        self->velocity.z = self->velocity.z >> 1;
    }
    switch (self->phase) {
        case 0:
            if ((data->hit.flags & HIT_BODY) != 0) {
                self->rotation.heading = self->rotation.heading + ANGLE_180 & ANGLE_MASK;
                AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                         self->position.components.y.parts.units,
                                         self->position.components.z.parts.units);
            }
            if (self->airborne == 0) {
                self->velocity.y = 0;
                self->velocity.z = self->velocity.z >> 1;
                self->phase++;
            }
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                heading = self->rotation.heading;
                self->animation = 6;
                ENTITY_START_STATE(self, 1);
                self->rotation.heading = heading + ANGLE_90 & ANGLE_MASK;
                data->recentHits = 0;
                data->status &=
                    ~(HANGEKAL_THROWN | HANGEKAL_STARTLED | HANGEKAL_HIT_HEAVY | HANGEKAL_LONG_HIT_COOLDOWN);
                self->step = 6;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, (int)self->velocity.y,
                          (int)self->velocity.z);
    data->status |= HANGEKAL_BOUNCES_OFF_WALLS;
    Hangekal_MoveWithCollision(self, data);
}
