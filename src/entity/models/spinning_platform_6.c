#include "entity.h"
#include "game_functions.h"
#include "models_props.h"
#include "model_map_hits.h"

/* 0x800FAD00 */
void SpinningPlatform_Variant2_FallAndSpin(Model *self)
{
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(self);
    switch (self->step) {
        case 0:
            self->velocity.y = 0;
            self->step = 1;
        case 1:
            self->position.components.y.value += self->velocity.y * 4096;
            self->velocity.y += 64;
            MoveAndRecordMapHits(self);
            if (data->flagData.bytes.flags & SPINNING_PLATFORM_CONTACT_FLOOR) {
                self->step = 2;
                self->airborne = 0;
                SetGameFlag(0x680);
            }
            break;
        case 2:
            break;
    }
    self->rotation.heading -= 128;
}
