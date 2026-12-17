#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "entity_allocators.h"

/* 0x800ECA18 */
void GlydesAirship_SpawnImpactAndShake(Actor *self, short *spot)
{
    Model *model;
    LongVector impactPoint;
    RotateVectorY(&impactPoint, self->rotation.heading, spot[0] * 16, spot[1] * 16, spot[2] * 16);
    model = CreateCommonModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 7;
        model->subtype = 0;
        model->variant = 0x10;
        model->spawnFlags |= 2;
        model->position.components.x.value = self->position.components.x.value + impactPoint.x;
        model->position.components.y.value = self->position.components.y.value + impactPoint.y;
        model->position.components.z.value = self->position.components.z.value + impactPoint.z;
        model->spawn.values.spawnValue = 0x80;
        model->spawn.values.spawnValue2 = 0;
        StartCameraShake(CAMERA_SHAKE_FORCE, 1024, 32);
    }
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 3;
        model->variant = 0;
        model->spawnFlags |= 2;
        model->position.components.x.value = self->position.components.x.value + impactPoint.x;
        model->position.components.y.value = self->position.components.y.value + impactPoint.y;
        model->position.components.z.value = self->position.components.z.value + impactPoint.z;
        model->spawn.settings.spawnSetting = 0;
        model->spawn.settings.spawnSetting2 = 0;
        model->spawn.values.spawnValue2 = 0;
    }
}
