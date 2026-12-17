#include "entity.h"
#include "game_functions.h"
#include "models_props.h"
#include "spinning_platform.h"

/* 0x800FB0F8 */
void SpinningPlatform_Variant1_RunMoveSteps(Model *self)
{
    g_spinningPlatformVariant1MoveSteps[self->step](self);
    self->rotation.heading -= 128;
    if (TestEntityMapCollision((struct EntityBody *)self) < 0)
        MoveEntityWithMapCollision((struct EntityBody *)self);
    AddModelBodyHitSphere(self);
}

/* 0x800FB880 */
void SpinningPlatform_Variant1_ShakeOnSignal(Model *self)
{
    ++self->turnAcceleration;
    if (ReadAreaSignal((signed char)SPINNING_PLATFORM_DATA(self)->flagData.bytes.signal, 0) & 1) {
        int tilt = self->turnAcceleration & 1 ? 32 : -32;
        self->rotation.roll = (int16_t)tilt;
    } else {
        self->rotation.roll = 0;
    }
    self->rotation.heading -= 128;
    AddModelBodyHitSphere(self);
}
