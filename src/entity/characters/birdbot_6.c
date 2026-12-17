#include "birdbot.h"
#include "entity.h"
#include "game_functions.h"

/* 0x800EE520 */
uint32_t Birdbot_UpdateCollisionFlags(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    BirdbotData *data = BIRDBOT_DATA(self);
    uint32_t collision;
    int bounced;
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & COLLISION_WALL) != 0) {
            data->contact |= 0x21;
        }
        if ((data->moveFlags & 1) != 0) {
            bounced = ReflectAnglesOnCollision(&self->rotation, collision);
            if (bounced != 0) {
                data->contact |= BIRDBOT_CONTACT_BOUNCE;
            }
        }
    }
    if ((signed char)self->onEntity != 0) {
        data->contact |= BIRDBOT_CONTACT_BUMPED;
    }
    return 0;
}
