#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "mandomantal_follow_route.h"
#include "mandomantal_route.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "reaverbots_small.h"
#include "sound_names.h"

/* 0x800ED484 */
void Mandomantal_SwimCalmly(Actor *self)
{
    EntityPosition goal = {0}; /* original stack */
    MandomantalData *data = MANDOMANTAL_DATA(self);
    int turnLeft;
    int barelyMoved;
    short currentRoll;
    if (self->phase == 0) {
        data->status = 0;
        self->phase = 1;
        self->animation = 0;
        data->animationFrame = 0;
        *(int *)&self->velocity = 0;
        self->velocity.z = -128;
        data->previousRoutePoint = 0;
        NEXT_RANDOM2();
        data->routePoint =
            g_mandomantalRoutePoints[(signed char)data->previousRoutePoint]
                .next[g_randomSeed & g_mandomantalRoutePoints[(signed char)data->previousRoutePoint].mask];
    }
    goal.x.parts.units = g_mandomantalRoutePoints[(signed char)data->routePoint].x;
    goal.z.parts.units = g_mandomantalRoutePoints[(signed char)data->routePoint].z;
    if ((signed char)self->animationPose == 0) {
        PlaySoundAt(SOUND_MANDOMANTAL_SWIM, &self->position.coordinates);
    }
    if ((data->status & MANDOMANTAL_AVOIDING_WALL) == 0 &&
        (data->contact & (MANDOMANTAL_CONTACT_WALL_X | MANDOMANTAL_CONTACT_WALL_Z)) != 0) {
        barelyMoved = 0;
        if (data->contact & MANDOMANTAL_CONTACT_WALL_X) {
            if (((self->position.components.z.parts.units - self->previousPosition.z.parts.units) < 0
                     ? self->previousPosition.z.parts.units - self->position.components.z.parts.units
                     : self->position.components.z.parts.units - self->previousPosition.z.parts.units) < 4)
                barelyMoved = 1;
        } else {
            if (((self->position.components.x.parts.units - self->previousPosition.x.parts.units) < 0
                     ? self->previousPosition.x.parts.units - self->position.components.x.parts.units
                     : self->position.components.x.parts.units - self->previousPosition.x.parts.units) < 4)
                barelyMoved = 1;
        }
        if (barelyMoved != 0) {
            data->timer = 48;
            data->status |= MANDOMANTAL_AVOIDING_WALL;
            data->previousRoutePoint = data->routePoint;
            NEXT_RANDOM2();
            data->routePoint =
                g_mandomantalRoutePoints[(signed char)data->previousRoutePoint]
                    .next[g_randomSeed & g_mandomantalRoutePoints[(signed char)data->previousRoutePoint].mask];
        }
    } else if (data->timer == 0) {
        data->status &= ~MANDOMANTAL_AVOIDING_WALL;
    } else {
        data->timer--;
    }
    turnLeft = TurnEntityToward((struct EntityBody *)self, GetHeadingTo(&goal, &self->position.coordinates), 8);
    if (IsPlayerStandingOnEntity(self) != 0) {
        self->position.components.y.parts.units -= 2;
        if (self->position.components.y.parts.units < -768) {
            self->position.components.y.parts.units = -768;
        }
    } else {
        self->position.components.y.parts.units += 2;
        if (self->position.components.y.parts.units > -384) {
            self->position.components.y.parts.units = -384;
        }
    }
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
    if (turnLeft > 16) {
        self->rotation.roll -= 2;
        if (self->rotation.roll < -ANGLE_45) {
            self->rotation.roll = -ANGLE_45;
        }
    } else if (turnLeft < -16) {
        self->rotation.roll += 2;
        if (self->rotation.roll > ANGLE_45) {
            self->rotation.roll = ANGLE_45;
        }
    } else {
        currentRoll = self->rotation.roll;
        if (currentRoll < -4) {
            self->rotation.roll = currentRoll + 2;
        } else if (currentRoll > 4) {
            self->rotation.roll = currentRoll - 2;
        } else {
            self->rotation.roll = 0;
        }
    }
    if ((data->status & MANDOMANTAL_IGNORES_HITS) == 0 && Mandomantal_TakeChipDamage(self) < 0) {
        self->step = 1;
        self->life = self->maxLife;
        ENTITY_RESET_PHASE(self);
        return;
    }
    if ((uint16_t)(self->position.components.x.parts.units - (goal.x.parts.units - 64)) < 128 &&
        (uint16_t)(self->position.components.z.parts.units - (goal.z.parts.units - 64)) < 128) {
        data->previousRoutePoint = data->routePoint;
        NEXT_RANDOM2();
        data->routePoint =
            g_mandomantalRoutePoints[(signed char)data->previousRoutePoint]
                .next[g_randomSeed & g_mandomantalRoutePoints[(signed char)data->previousRoutePoint].mask];
    }
}
