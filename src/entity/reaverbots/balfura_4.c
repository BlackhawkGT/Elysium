#include "entity.h"
#include "entity_views.h"
#include "angles.h"
#include "random.h"
#include "balfura_geetz_gatz_data.h"

/* 0x800EADC4 */
void Balfura_FlyAround(Actor *self)
{
    BalfuraData *data = BALFURA_DATA(self);
    short angle;
    ShortVector position;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    if (position.x < -1024 || position.x > 2048 || position.z < -1536 || position.z > 1536) {
        data->timer = 1;
        data->statusData.status |= 2;
        ENTITY_START_PHASE(self, 0x808);
    } else {
        data->statusData.status &= ~2;
        if (--data->timer == 0) {
            data->timer = 60;
            ENTITY_START_PHASE(self, NEXT_RANDOM2() & 0x707);
        }
    }
    if (position.y < -1536) {
        self->subPhase = 7;
    }
    switch (self->phase) {
        case 0:
        case 1:
        center:
            if (self->turnSpeed - 2 >= 0) {
                ACTOR_DATA(self)->turning.turnAcceleration = -2;
            } else if (self->turnSpeed + 2 <= 0) {
                self->turnAcceleration = 2;
            } else {
                self->turnSpeed = 0;
                self->turnAcceleration = 0;
            }
            break;
        case 2:
        case 3:
        case 4:
            angle = 1 << (self->phase - 1);
        right:
            if (self->turnSpeed < angle) {
                self->turnAcceleration = 2;
            } else {
                self->turnAcceleration = 0;
            }
            break;
        case 5:
        case 6:
        case 7:
            angle = 1 << (self->phase - 4);
        left:
            if (self->turnSpeed > -angle) {
                ACTOR_DATA(self)->turning.turnAcceleration = -2;
            } else {
                self->turnAcceleration = 0;
            }
            break;
        case 8:
            angle = self->rotation.heading - data->headingToPoint;
            if (angle >= ANGLE_180) {
                angle -= ANGLE_360;
            }
            if (angle < -ANGLE_180) {
                angle += ANGLE_360;
            }
            if (angle > 128) {
                angle = 32;
                goto left;
            }
            if (angle < -128) {
                angle = 32;
                goto right;
            }
            goto center;
    }
    switch (self->subPhase) {
        case 0:
        case 1:
        case 2:
            if (self->velocity.z - 4 < 512) {
                self->acceleration.z = 4;
            } else {
                self->velocity.z = 512;
                self->acceleration.z = 0;
            }
            break;
        case 3:
        case 4:
            if (self->velocity.z - 4 < 384) {
                self->acceleration.z = 4;
            } else if (self->velocity.z + 4 > 384) {
                self->acceleration.z = -4;
            } else {
                self->velocity.z = 384;
                self->acceleration.z = 0;
            }
            break;
        case 5:
        case 6:
            if (self->velocity.z - 4 < 256) {
                self->acceleration.z = 4;
            } else if (self->velocity.z + 4 > 256) {
                self->acceleration.z = -4;
            } else {
                self->velocity.z = 256;
                self->acceleration.z = 0;
            }
            break;
        case 7:
            if (self->velocity.z - 4 < 128) {
                self->acceleration.z = 4;
            } else if (self->velocity.z + 4 > 128) {
                self->acceleration.z = -4;
            } else {
                self->velocity.z = 128;
                self->acceleration.z = 0;
            }
            break;
        case 8:
            if (self->velocity.z + 8 > 128) {
                self->acceleration.z = -8;
            } else {
                self->velocity.z = 128;
                self->acceleration.z = 0;
            }
            break;
    }
    if ((data->statusData.status & 1) == 0) {
        if (self->position.components.y.parts.units >= -1024) {
            data->statusData.status |= 1;
            data->bobTimerData.bobTimer = 1;
            self->acceleration.y = -8;
        }
    } else {
        if (data->bobTimerData.bobTimer < 32) {
            self->acceleration.y = -8;
        } else {
            self->acceleration.y = 8;
        }
        data->bobTimerData.bobTimer = (data->bobTimerData.bobTimer + 1) & 0x3f;
    }
    if (data->statusData.status & 8) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}
