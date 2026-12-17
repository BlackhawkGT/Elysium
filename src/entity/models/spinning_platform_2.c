#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "models_props.h"
#include "scalar_types.h"

/* 0x800FB210 */
void SpinningPlatform_Variant1_WaitForSignal(Model *self)
{
    self->rotation.roll = 0;
    if (ReadAreaSignal((signed char)SPINNING_PLATFORM_DATA(self)->flagData.bytes.signal, 0) & 1) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        self->rotation.roll = 32;
    }
}

/* 0x800FB25C */
void SpinningPlatform_Variant1_ShakeForTime(Model *self)
{
    self->rotation.roll = -self->rotation.roll;
    if (self->phase == 0) {
        self->turnAcceleration = 90;
        ENTITY_START_PHASE(self, 1);
    }
    --self->turnAcceleration;
    if ((int16_t)self->turnAcceleration == 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}
