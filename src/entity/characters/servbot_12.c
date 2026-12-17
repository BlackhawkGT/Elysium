#include "game_functions.h"
#include "game_macros.h"
#include "angles.h"
#include "entity.h"
#include "game_globals.h"
#include "jagd_krabbe.h"
#include "player.h"
#include "player_struct.h"
#include "random.h"
#include "struct_copies.h"
#include "world_units.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800EDDF8 */
void FireJagdKrabbeShot(Actor *self)
{
    SceneObject *shot;
    PartPosition *partPosition;
    EntityPosition *shotPosition;
    EntityPosition target;
    LongVector muzzle;
    EntityRotation aim;
    int sideOffset;
    JagdKrabbeData *data = JAGD_KRABBE_DATA(self);
    target.x.value = g_player.position.components.x.value;
    target.y.value = g_player.position.components.y.value - WORLD_UNITS(100);
    target.z.value = g_player.position.components.z.value;
    aim.pitch = self->rotation.pitch;
    aim.roll = self->rotation.roll;
    if ((data->battleData.battle.status & JAGD_KRABBE_FIRE_BACKWARD) == 0) {
        aim.heading = self->rotation.heading;
        muzzle = RotateVectorYXZ(&aim, self->moveHeading << 4, 0, -5120);
    } else {
        if (self->step != 5) {
            aim.heading = (self->rotation.heading + ANGLE_180) & ANGLE_MASK;
        } else {
            aim.heading =
                (((int16_t)((NEXT_RANDOM2() << 6) & 0xf800) >> 8) + self->rotation.heading + ANGLE_180) & ANGLE_MASK;
        }
        sideOffset = self->moveHeading << 4;
        muzzle = RotateVectorYXZ(&aim, (self->moveHeading << 5) + sideOffset, 0, -5120);
    }
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
        shot->type = 9;
        shot->variant = 3;
        shot->spawnFlags |= 2;
        shot->spawn.values.spawnValue = 0x40;
        shot->spawn.values.spawnValue2 = data->battleData.battle.stats->attackDamage;
        partPosition = GetModelPartPosition(self, 0);
        shot->position.components.x.value = (partPosition->x << 16) + muzzle.x;
        if ((data->battleData.battle.status & JAGD_KRABBE_FIRE_BACKWARD) == 0) {
            shot->position.components.y.value = (partPosition->y + 240 << 16) + muzzle.y;
        } else {
            shot->position.components.y.value = (partPosition->y - 192 << 16) + muzzle.y;
        }
        shot->position.components.z.value = (partPosition->z << 16) + muzzle.z;
        shotPosition = &shot->position.coordinates;
        aim.pitch = ANGLE_180 - GetPitchTo(&target, shotPosition);
        shot->rotation.pitch = aim.pitch;
        shot->rotation.heading = aim.heading;
        shot->rotation.roll = aim.roll;
    }
}
