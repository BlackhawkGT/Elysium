#include "entity.h"
#include "game_functions.h"
#include "servbot.h"

/* 0x800ED71C */
int UpdateServbotContactFlags(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint32_t collision;
    ServbotData *data;

    collision = self->entityCollision;
    data = SERVBOT_DATA(self);
    if (collision != 0) {
        if (collision & COLLISION_WALL) {
            data->contact |= 0x21;
        }
        if ((data->behavior & SERVBOT_BOUNCES) && ReflectAnglesOnCollision(&self->rotation, collision) != 0) {
            data->contact |= SERVBOT_CONTACT_BOUNCE;
        }
    }
    if ((signed char)self->onEntity != 0) {
        data->contact |= SERVBOT_CONTACT_ON_ENTITY;
    }
    return 0;
}
