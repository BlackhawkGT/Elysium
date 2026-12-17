#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "models_misc.h"
#include "scalar_types.h"
#include "glyde_bomb.h"

/* 0x800F70B8 */
void GlydeBomb_CarriedOrThrown(Model *self)
{
    if (self->step == 0) {
        GlydeBomb_Carried(self);
    } else {
        FallAndBounceGlydeBomb(self);
    }
}

/* 0x800F72AC */
void GlydeBomb_WaitForReleaseSignal(Model *self)
{
    if (self->step == 0) {
        GLYDE_BOMB_DATA(self)->flags = 4;
        self->step = 1;
    }
    switch ((signed char)self->spawn.settings.spawnSetting) {
        case 1:
            ENTITY_START_STATE(self, 1);
            break;
        case 2:
            ENTITY_START_STATE(self, 4);
            break;
    }
}

/* 0x800F71F0 */
void FallAndBounceGlydeBomb(Model *self)
{
    int bounced;
    if ((GLYDE_BOMB_DATA(self)->hit.flags & (HIT_BODY | HIT_TOUCH)) != 0) {
        ENTITY_START_STATE(self, 4);
        GlydeBomb_Explode(self);
        return;
    }
    self->rotation.pitch += 256;
    bounced = MoveAndBounceGlydeBomb(self, self->rotation.heading);
    if (bounced != 0) {
        if (self->phase == 0) {
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += self->acceleration.y;
            self->airborne = 1;
            ENTITY_START_PHASE(self, 1);
        } else {
            self->airborne = 0;
            ENTITY_START_STATE(self, 0x101); /* State 1, step 1. */
        }
    }
    CheckGlydeBombMapCollision(self);
}

/* 0x800F7438 */
int MoveAndBounceGlydeBomb(Model *self, int angle)
{
    if (GLYDE_BOMB_DATA(self)->status & 2) {
        self->velocity.y = -self->velocity.y >> 2;
        self->velocity.z >>= 2;
        self->rotation.pitch = 0;
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, angle, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    if (self->velocity.y > 2048) {
        self->velocity.y = 2048;
    }
    return 0;
}

/* 0x800F74E0 */
int CheckGlydeBombMapCollision(Model *self)
{
    GlydeBombData *data = GLYDE_BOMB_DATA(self);
    uint32_t testedCollision;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    data->status = 0;
    testedCollision = TestEntityMapCollision(self);
    if (testedCollision & COLLISION_OFF_MAP) {
        data->status |= 8;
    }
    if ((int32_t)testedCollision < 0) {
        uint32_t collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        self->mapCollision = collision;
        if (collision & COLLISION_WALL) {
            data->status = 1;
        }
        if ((data->flags & GLYDE_BOMB_BOUNCES) && ReflectAnglesOnCollision(&self->rotation, collision)) {
            data->status |= 2;
        }
    }
    return 0;
}
