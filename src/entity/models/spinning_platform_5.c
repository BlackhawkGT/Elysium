#include "entity.h"
#include "fixed_point.h"
#include "models_props.h"
#include "scalar_types.h"
#include "spinning_platform.h"

/* 0x800FAAF8 */
void ResetUniformScale(Model *entity)
{
    entity->scale.x = 512;
    entity->scale.y = 512;
    entity->scale.z = 512;
}

/* 0x800FA4E8 */
void StopMotionAndResetScale(Model *entity)
{
    *(uint32_t *)&entity->velocity = 0;
    *(uint32_t *)&entity->acceleration = 0;
    ResetUniformScale(entity);
}

/* 0x800FA4A4 */
void SpinningPlatform_StartSliding(Model *self)
{
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(self);
    StopMotionAndResetScale(self);
    data->modeData.bytes.mode = 6;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800FA7C4 */
void SpinningPlatform_StartSpinning(Model *self)
{
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(self);
    StopMotionAndResetScale(self);
    data->modeData.bytes.mode = 7;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800FA450 */
void SpinningPlatform_RunSlidingStep(Model *self)
{
    self->tint = ENTITY_TINT_NORMAL;
    g_spinningPlatformSlidingSteps[self->step](self);
    MoveAndRevertOnVerticalHit(self);
}

/* 0x800FA780 */
void SpinningPlatform_RunSpinningStep(Model *self)
{
    self->tint = ENTITY_TINT_NORMAL;
    g_spinningPlatformSpinningSteps[self->step](self);
}
