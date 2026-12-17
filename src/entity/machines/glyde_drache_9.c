#include "ps1_libc.h"
#include "drache_ships.h"
#include "entity.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "camera_orbit.h"
#include "game_globals.h"

/* 0x800F307C */
void GlydeDrache_TurnTowardHeading(Model *self)
{
    int delta;
    int target;
    short speed;
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    target = data->climb * 4;
    delta = ShortestAngleDelta12(self->rotation.pitch, target);
    if ((uint32_t)(delta + 8) < 16) {
        self->rotation.pitch = target;
    } else {
        self->rotation.pitch += (delta > 0) ? 8 : -8;
    }
    if ((data->status & GLYDE_DRACHE_NO_BANKING) == 0) {
        delta = ShortestAngleDelta12(self->rotation.heading, self->previousRotation.heading);
        speed = self->velocity.z;
        if (speed != 0) {
            self->moveHeading = delta * (abs(speed >> 6) + 2);
        } else {
            self->moveHeading = delta * 2;
        }
        target = self->moveHeading;
        delta = ShortestAngleDelta12(self->rotation.roll, target);
        if ((uint32_t)(delta + 8) < 16) {
            self->rotation.roll = target;
            return;
        }
        self->rotation.roll += (delta > 0) ? 8 : -8;
    }
}

/* 0x800F1120 */
void RotateAroundPivot(Model *self)
{
    int sine;
    int cosine;
    sine =
        (SIN_AT((self->previousRotation.heading & 0xfff) * 4) - SIN_AT((self->rotation.heading & 0xfff) * 4)) * 35 >> 9;
    cosine =
        (COS_AT((self->previousRotation.heading & 0xfff) * 4) - COS_AT((self->rotation.heading & 0xfff) * 4)) * 35 >> 9;
    self->position.components.x.parts.units -= sine;
    self->position.components.z.parts.units -= cosine;
}
