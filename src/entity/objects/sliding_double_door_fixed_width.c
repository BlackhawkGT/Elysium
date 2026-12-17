#include "angles.h"
#include "entity.h"
#include "game_globals.h"
#include "models_misc.h"
#include "player_struct.h"
#include "scene_entity_functions.h"

/* 0x800D2360 */
void SlidingDoubleDoorFixedWidth_Slide(Model *self)
{
    signed char quarter;
    int speed;
    short step;
    SlidingDoorData *destination = SLIDING_DOOR_DATA(self);
    int arrived;
    quarter = ((*(short *)&g_playerRotY + 512) & ANGLE_MASK) >> 10;
    switch (self->step) {
        case 0:
            self->velocity.x = 0;
            self->velocity.z = 0;
            break;
        case 1:
            if (self->phase == 0) {
                speed = (self->variant & 1) ? -12 : 12;
                self->velocity.x = speed * g_slidingDoubleDoorFixedWidthSines[quarter];
                self->velocity.z = speed * g_slidingDoubleDoorFixedWidthSines[quarter + 1];
                destination->targetX = self->velocity.x * 12 + self->position.components.x.parts.units;
                destination->targetZ = self->position.components.z.parts.units + self->velocity.z * 12;
                self->phase++;
            }
            break;
        case 2:
            if (self->phase == 0) {
                speed = (self->variant & 1) ? 16 : -16;
                self->velocity.x = speed * g_slidingDoubleDoorFixedWidthSines[quarter];
                self->velocity.z = speed * g_slidingDoubleDoorFixedWidthSines[quarter + 1];
                destination->targetX = self->velocity.x * 9 + self->position.components.x.parts.units;
                destination->targetZ = self->position.components.z.parts.units + self->velocity.z * 9;
                self->phase++;
            }
            break;
    }
    step = self->velocity.x;
    if (step != 0) {
        arrived = 0;
        if (step > 0) {
            arrived = destination->targetX <= self->position.components.x.parts.units;
        } else if (destination->targetX >= self->position.components.x.parts.units) {
            arrived = 1;
        }
        if (arrived) {
            self->position.components.x.parts.units = destination->targetX;
            self->velocity.x = 0;
        } else {
            self->position.components.x.parts.units += self->velocity.x;
        }
    }
    step = self->velocity.z;
    if (step != 0) {
        arrived = 0;
        if (step > 0) {
            arrived = destination->targetZ <= self->position.components.z.parts.units;
        } else if (destination->targetZ >= self->position.components.z.parts.units) {
            arrived = 1;
        }
        if (arrived) {
            self->position.components.z.parts.units = destination->targetZ;
            self->velocity.z = 0;
        } else {
            self->position.components.z.parts.units += self->velocity.z;
        }
    }
}
