#include "entity.h"
#include "game_functions.h"
#include "matrix_battery_motion.h"
#include "mirumijee_matrix_battery.h"
#include "player_struct.h"
#include "struct_copies.h"
#include "entity_model_parts.h"

/* 0x800EC248 */
EntityPosition MatrixBattery_GetMuzzlePosition(Actor *self)
{
    LongVector barrelToMuzzle;
    PartPosition *partPosition;
    EntityRotation angles;
    EntityPosition muzzle;
    MatrixBatteryData *data = MATRIX_BATTERY_DATA(self);
    angles.pitch = data->barrelPitch;
    angles.heading = self->rotation.heading + data->turretTurn;
    angles.roll = 0;
    barrelToMuzzle = RotateVectorYXZ(&angles, 0, -512, -4096);
    partPosition = GetModelPartPosition(self, 2);
    muzzle.x.value = (partPosition->x << 16) + barrelToMuzzle.x;
    muzzle.y.value = (partPosition->y << 16) + barrelToMuzzle.y;
    muzzle.z.value = (partPosition->z << 16) + barrelToMuzzle.z;
    return muzzle;
}
