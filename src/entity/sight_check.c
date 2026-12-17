#include "entity_sight_check_views.h"
#include "entity_sight_checks.h"
#include "game_functions.h"
#include "collision_shape.h"
#include "effects_small.h"
#include "entity.h"
#include "game_macros.h"
#include "position_math_functions.h"
#include "struct_copies.h"

/* 0x80044F40 */
SmallEntity *StartSightCheckToPosition(Actor *entity, uint32_t height, const PartPosition *from, const uint32_t *target,
                                       uint32_t range, uint8_t *result, uint32_t maxSteps)
{
    SmallEntity *check;
    SmallEffectData *data;

    check = CreateSmallEntity();
    if (check != 0) {
        check->flags = 1;
        check->type = 7;
        check->variant = 1;
        check->spawnFlags = check->spawnFlags | entity->spawnFlags & 7;
        ((SightCheckData *)check)->position.from = *from;
        check->extra.height = (int16_t)height;
        check->spawn.values.spawnValue = (int16_t)range;
        check->spawn.settings.spawnSetting3 = (uint8_t)maxSteps;
        check->spawn.settings.spawnSetting4 = entity->index;
        ((SightCheckData *)check)->state.result = result;
        data = &((SightCheckData *)check)->work.data;
        data->extra.sight.targetX = target[0];
        data->extra.sight.targetZData.targetZ = target[1];
        data->extra.sight.targetZData.attachment.speed = (int16_t)((range & 0xffff0000u) >> 12);
        *result = SIGHT_CHECK_STARTED;
    }
    return check;
}

extern CollisionShape g_sightCheckBounds;
extern LongVector g_sightCheckStep;

/* 0x800FAD88 */
void UpdateSightCheck(SmallEntity *self)
{
    int result;
    int dx;
    int dy;
    int dz;
    int height;
    int value;
    EntityPosition current;
    EntityPosition previous;
    ShortVector *position;
    uint32_t heading;
    int stepCount;
    SmallEffectData *data = SMALL_EFFECT_DATA(self);

    if (self->variant == 0) {
        GetEntityPartPosition(data->extra.sight.targetZData.attachment.entity,
                              data->extra.sight.targetZData.attachment.part, (uint16_t *)&g_sightTarget);
    } else {
        g_sightTarget.words[0] = SMALL_EFFECT_DATA(self)->extra.sight.targetX;
        g_sightTarget.words[1] = SMALL_EFFECT_DATA(self)->extra.sight.targetZData.targetZ;
    }
    height = self->extra.height;
    /* This one variable holds the box size, then the speed, then the step count. */
    stepCount = self->spawn.values.spawnValue;
    position = &self->position;
    g_sightCheckBounds.minX = g_sightCheckBounds.minY = g_sightCheckBounds.minZ = -stepCount;
    g_sightCheckBounds.maxX = g_sightCheckBounds.maxY = g_sightCheckBounds.maxZ = stepCount;
    stepCount = data->extra.sight.targetZData.attachment.speed;
    heading = GetHeadingToShort(&g_sightTarget.point.x, &position->x);
    RotateVectorY(&g_sightCheckStep, heading, 0, 0, -stepCount);
    stepCount = (GetDistanceXZShort(&position->x, &g_sightTarget.point.x) << 4) / stepCount;
    if (g_currentStage == 0x50) { /* original stack */
        ORIGINAL_STACK(0x1F800370) =
            (OriginalSmallEntityAddress(self) & 0xffff0000) | (uint16_t)(g_sightTarget.point.x - position->x);
        ORIGINAL_STACK(0x1F800374) = 0x800F0000 | (uint16_t)(g_sightTarget.point.z - position->z);
        ORIGINAL_STACK(0x1F800378) = 0x800FAE9C;
    } /* end of original stack */
    if (stepCount == 0) {
        *((SightCheckData *)self)->state.result = SIGHT_CHECK_STARTED | SIGHT_CHECK_DONE;
        RemoveSmallEntity(self);
        return;
    }
    current.x.value = position->x << 16;
    current.y.value = self->position.y << 16;
    /* This variable is reused too. It holds the target height here and the step limit below. */
    value = (g_sightTarget.point.y >> g_mapScaleShift) << 16;
    dy = (value - current.y.value) / stepCount;
    current.z.value = self->position.z << 16;
    previous = current;
    dx = g_sightCheckStep.x;
    dz = g_sightCheckStep.z;
    value = (signed char)self->spawn.settings.spawnSetting3;
    if (stepCount > value) {
        stepCount = value;
    }
    result = SIGHT_CHECK_STARTED;
    while (stepCount-- > 0U) {
        current.x.value += dx;
        current.y.value += dy;
        current.z.value += dz;
        if (TestLineMapCollision(&current, &previous, &g_sightCheckBounds, height) < 0) {
            result = SIGHT_CHECK_STARTED | SIGHT_CHECK_DONE | SIGHT_CHECK_BLOCKED;
            break;
        }
        previous = current;
    }
    self->position.x = current.x.parts.units;
    self->position.y = current.y.parts.units;
    self->position.z = current.z.parts.units;
    if (g_currentStage == 0x50) { /* original stack */
        ORIGINAL_STACK(0x1F800370) = (uint32_t)result;
        ORIGINAL_STACK(0x1F800374) = (uint32_t)stepCount;
        ORIGINAL_STACK(0x1F800378) = 0x800FB01C;
    } /* end of original stack */
    if (*(signed char *)GetEntityByHandle((signed char)self->spawn.settings.spawnSetting4) == 0) {
        RemoveSmallEntity(self);
    } else {
        *((SightCheckData *)self)->state.result = result;
        if (result & SIGHT_CHECK_DONE) {
            RemoveSmallEntity(self);
        }
    }
}
