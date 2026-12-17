#include "drache_ships.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "entity_allocators.h"

/* 0x800F2888 */
void GlydeDracheAce_RetreatSmoking(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    uint32_t result;
    short *forwardSpeed;
    Model *spawned;
    uint32_t heightError;
    if (self->step == 0) {
        self->step = 1;
        StartPendulumSwing(self);
    }
    forwardSpeed = &self->velocity.z;
    result = ApproachMagnitude(forwardSpeed, self->acceleration.z, 1024);
    if (result != 0) {
        self->velocity.z = -1024;
    }
    self->velocity.y = 0;
    heightError = self->position.components.y.parts.units - self->mapCollision;
    if ((int)heightError > 0) {
        self->velocity.y = -256;
    }
    if ((int)heightError < 0) {
        self->velocity.y = 256;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, *forwardSpeed);
    if (heightError != 0 && (int)(heightError ^ (self->position.components.y.parts.units - self->mapCollision)) < 0) {
        self->position.components.y.parts.units = self->mapCollision;
    }
    data->status |= GLYDE_DRACHE_NO_BANKING;
    result = UpdatePendulumSwing(self);
    if (result != 0) {
        data->moveFlags &= ~GLYDE_DRACHE_PENDULUM_SWING;
        data->status &= ~GLYDE_DRACHE_NO_BANKING;
        SetGameFlag((uint16_t)self->spawn.values.spawnValue);
    }
    if ((data->status & GLYDE_DRACHE_ROTATE_AROUND_PIVOT) != 0) {
        RotateAroundPivot(self);
    }
    GlydeDrache_TurnTowardHeading(self);
    GlydeDrache_CheckMapCollision(self);
    if ((data->legTimer & 1) == 0) {
        spawned = CreateStageModel();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 3;
            spawned->variant = 0;
            spawned->spawnFlags |= 2;
            spawned->position.components.x.parts.units = self->position.components.x.parts.units;
            spawned->position.components.y.parts.units = self->position.components.y.parts.units;
            spawned->position.components.z.parts.units = self->position.components.z.parts.units;
            spawned->spawn.settings.spawnSetting = 0;
            spawned->spawn.settings.spawnSetting2 = 0;
            spawned->spawn.values.spawnValue2 = 4;
        }
    }
}
