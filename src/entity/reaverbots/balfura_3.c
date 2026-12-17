#include "balfura_geetz_gatz_data.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"

/* 0x800F8784 */
void AddBalfuraHitSphere(Actor *self)
{
    uint16_t center[3];
    BalfuraData *data;
    int noLockOn;
    data = BALFURA_DATA(self);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    center[0] = self->position.components.x.parts.units;
    center[1] = self->position.components.y.parts.units;
    center[2] = self->position.components.z.parts.units;
    noLockOn = data->distance;
    if (noLockOn >= 3072)
        noLockOn = HIT_NO_LOCK_ON;
    else
        noLockOn = 0;
    AddHitSphere(center, &data->hit, ((uint32_t)self->index << 24 | HIT_CLASS_ENEMY) | noLockOn | 0x10,
                 HIT_KNOCKDOWN | HIT_BODY | 1);
}
