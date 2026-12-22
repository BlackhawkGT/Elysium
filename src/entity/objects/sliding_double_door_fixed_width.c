#include "angles.h"
#include "entity.h"
#include "entity_dispatch.h"
#include "game_functions.h"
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

/* 0x800D25F4 */
void SlidingDoubleDoorFixedWidth_Remove(Model *self)
{
    RemoveModel(self);
}

/* 0x800D220C */
void SlidingDoubleDoorFixedWidth_Init(Model *self)
{
    Player *player = &g_player;
    short quarter;
    enum { HALF_WIDTH = 160 };
    int dx;
    int dz;
    uint8_t *variant = &self->variant;
    if (AttachEntityModelVariant(self, variant) == 0) {
        self->state = 0;
        return;
    }
    quarter = (player->rotation.heading & ANGLE_MASK) >> 10;
    if ((self->variant & 1) != 0) {
        dx = g_slidingDoubleDoorFixedWidthSines[quarter] * -HALF_WIDTH;
        dz = g_slidingDoubleDoorFixedWidthSines[quarter + 1] * -HALF_WIDTH;
    } else {
        dx = g_slidingDoubleDoorFixedWidthSines[quarter] * HALF_WIDTH;
        dz = g_slidingDoubleDoorFixedWidthSines[quarter + 1] * HALF_WIDTH;
    }
    self->position.components.x.parts.units += dx;
    self->position.components.z.parts.units += dz;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->rotation.heading = (player->rotation.heading + ANGLE_180) & ANGLE_MASK;
    self->velocity.z = 0;
    self->velocity.y = 0;
    self->velocity.x = 0;
    SAVE_PREVIOUS_FACING(self);
    self->previousPosition = self->position.coordinates;
    self->state++;
}

extern ModelFunc g_slidingDoubleDoorFixedWidthStates[];

/* 0x800D21D0 */
void UpdateSlidingDoubleDoorFixedWidth(Model *self)
{
    ENTITY_HANDLER(self, g_slidingDoubleDoorFixedWidthStates, state)(self);
}
