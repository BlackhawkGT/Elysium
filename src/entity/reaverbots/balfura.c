#include "angles.h"
#include "balfura_geetz_gatz_data.h"
#include "balfura_callbacks.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_struct.h"
#include "position_math_functions.h"
#include "struct_copies.h"
#include "entity_animation_functions.h"

/* 0x800F7D08 */
void Balfura_RunFlightSteps(Actor *self)
{
    uint32_t hit;
    uint32_t damage;
    short here[3];
    short point[3];
    BalfuraData *data = BALFURA_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    here[0] = self->position.components.x.parts.units;
    here[1] = self->position.components.y.parts.units;
    here[2] = self->position.components.z.parts.units;
    point[0] = g_player.position.components.x.parts.units;
    point[1] = g_player.position.components.y.parts.units;
    point[2] = g_player.position.components.z.parts.units;
    data->distance = GetDistance3DShort((struct ShortVector *)point, (struct ShortVector *)here);
    point[0] = 512;
    point[1] = -1024;
    point[2] = 0;
    data->distanceXZ = (short)GetDistanceXZShort(point, here);
    data->headingToPoint = (short)GetHeadingToShort(point, here);
    if ((data->parent->spawn.settings.spawnSetting & GALGALFUMMI_ARENA_BOSS_BELOW_HALF_LIFE) != 0 &&
        (data->statusData.status & 1) != 0) {
        data->statusData.status |= 8;
    }
    if ((data->statusData.status & 4) != 0) {
        data->parent->spawn.settings.spawnSetting |= GALGALFUMMI_ARENA_BALFURA_AT_CENTER;
    }
    g_balfuraFlightSteps[self->step](self);
    if (data->headingToPoint >= ANGLE_180) {
        data->headingToPoint -= ANGLE_360;
    }
    if (self->rotation.heading >= ANGLE_180) {
        self->rotation.heading -= ANGLE_360;
    }
    if (self->rotation.heading < -ANGLE_180) {
        self->rotation.heading += ANGLE_360;
    }
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    self->rotation.heading = (self->rotation.heading + (self->turnSpeed += self->turnAcceleration)) & ANGLE_MASK;
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, -self->velocity.z);
    if (TestEntityMapCollision(self) < 0 &&
        (MoveEntityWithMapCollision((struct EntityBody *)self) & COLLISION_WALL) != 0) {
        self->position.coordinates = self->previousPosition;
    }
    if ((data->hit.flags & HIT_ATTACK) != 0 && self->step != 0) {
        self->spawn.settings.spawnSetting2 = 1;
        self->state = 3;
    } else {
        hit = data->hit.flags;
        damage = 0;
        if ((hit & (HIT_TOUCH | HIT_FROM_PLAYER)) != 0) {
            damage = hit & HIT_DAMAGE;
            self->tint = ENTITY_TINT_FLASH;
        }
        if (damage != 0 && AddEntityLife(self, -damage) != 0) {
            data->parent->spawn.settings.spawnSetting &= ~GALGALFUMMI_ARENA_BALFURA_PRESENT;
            self->state = 2;
            data->timer = 20;
        }
    }
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->spawn.settings.spawnSetting4);
    } else {
        StepPrimaryAnimation(self);
    }
    AddBalfuraHitSphere(self);
}
