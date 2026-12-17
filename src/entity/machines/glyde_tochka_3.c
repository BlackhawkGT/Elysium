#include "entity.h"
#include "machine_functions.h"
#include "reaverbots_small.h"
#include "scalar_types.h"

/* 0x800F0180 */
void GlydeTochka_StopAndResetScale(Actor *self)
{
    GlydeTochkaData *data = GLYDE_TOCHKA_DATA(self);
    self->animation = 0;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = 0;
    self->acceleration.z = 0;
    SetGlydeTochkaScale(self);
    data->extra.timer = 128;
}
