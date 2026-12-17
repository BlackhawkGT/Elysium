#include "effect_functions.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "game_globals.h"
#include "angles.h"
#include "player_struct.h"
#include "scene_objects.h"
#include "position_math_functions.h"
#include "sera_circling_orb.h"

/* 0x800F0E34 */
int SeraCirclingOrb_FlyAtPlayer(SceneObject *self, SeraCirclingOrbData *data)
{
    EntityPosition *position;
    int damageResult;
    short center[3];
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    position = &self->position.coordinates;
    self->previousPosition = self->position.coordinates;
    self->rotation.heading -= 64;
    if (self->entityCollision || (data->hit.flags & HIT_TOUCH))
        return 1;
    --data->lifetime;
    if (data->lifetime) {
        SeraCirclingOrb_AimAtPointNearPlayer(self, data, 16);
        MovePositionByRotation(position, &data->angles, 0, 0, self->velocity.z);
        self->tint = ENTITY_TINT_NORMAL;
        damageResult = SeraCirclingOrb_ApplyDamage(self, data);
        if (damageResult != 0) {
            if (damageResult < 0)
                return 1;
        }
        center[0] = self->position.components.x.parts.units;
        center[1] = self->position.components.y.parts.units;
        center[2] = self->position.components.z.parts.units;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        AddHitSphere(center, &data->hit, (uint32_t)self->index << 24 | 0x400010, data->attack | HIT_BODY);
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        if (data->owner->life < 0) {
            self->state = 3;
        }
        return 0;
    }
    return 1;
}

/* 0x800F10F0 */
void SeraCirclingOrb_AimAtPointNearPlayer(SceneObject *self, SeraCirclingOrbData *data, int turnSpeed)
{
    EntityPosition target;
    int yaw;
    int pitch;
    int delta;
    int pitchTurnSpeed;

    target.x.value =
        g_player.position.components.x.value + *(rcossin_tbl + (data->angles.heading & ANGLE_MASK) * 2 + 1) * 2048;
    target.y.value = g_player.position.components.y.value - ((self->variant * 16 + 64) << 16);
    target.z.value =
        g_player.position.components.z.value + *(rcossin_tbl + (data->angles.heading & ANGLE_MASK) * 2) * 2048;
    yaw = GetHeadingTo(&target, &self->position.coordinates);
    pitch = ANGLE_180 - GetPitchTo(&target, &self->position.coordinates);
    if (turnSpeed > (ShortestAngleDelta12(yaw, data->angles.heading) < 0
                         ? -(delta = ShortestAngleDelta12(yaw, data->angles.heading))
                         : (delta = ShortestAngleDelta12(yaw, data->angles.heading)))) {
        data->angles.heading = (short)yaw;
    } else if (delta > 0) {
        data->angles.heading -= (short)turnSpeed;
    } else {
        data->angles.heading += (short)turnSpeed;
    }
    pitchTurnSpeed = turnSpeed >> 1;
    if (pitchTurnSpeed > (ShortestAngleDelta12(pitch, data->angles.pitch) < 0
                              ? -(delta = ShortestAngleDelta12(pitch, data->angles.pitch))
                              : (delta = ShortestAngleDelta12(pitch, data->angles.pitch)))) {
        data->angles.pitch = (short)pitch;
    } else if (delta > 0) {
        data->angles.pitch -= (short)(turnSpeed >> 1);
    } else {
        data->angles.pitch += (short)(turnSpeed >> 1);
    }
}
