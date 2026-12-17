#include "drache_ships.h"
#include "glyde_drache_state1.h"
#include "entity.h"
#include "game_functions.h"
#include "scalar_types.h"

/* 0x800F49BC */
void GlydeDracheAce_Fight(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    int hitResult;
    hitResult = GlydeDracheAce_TakeDamage(self);
    switch (hitResult) {
        case 1:
            if ((data->status & 4) == 0 && (data->moveFlags & GLYDE_DRACHE_PENDULUM_SWING) == 0) {
                data->moveFlags |= GLYDE_DRACHE_PENDULUM_SWING;
                StartPendulumSwing(self);
            }
            break;
        case 2:
            if (self->variant == 0 || self->variant == 3) {
                ENTITY_START_STATE(self, 2);
                GlydeDrache_Destroy(self);
                return;
            }
            ENTITY_START_STATE(self, 3);
            GlydeDracheAce_RetreatSmoking(self);
            return;
    }
    g_glydeDracheAceFightSteps[self->step](self);
    if ((data->moveFlags & GLYDE_DRACHE_PENDULUM_SWING) != 0) {
        data->status |= GLYDE_DRACHE_NO_BANKING;
        hitResult = UpdatePendulumSwing(self);
        if (hitResult != 0) {
            data->moveFlags &= ~GLYDE_DRACHE_PENDULUM_SWING;
            data->status &= ~GLYDE_DRACHE_NO_BANKING;
        }
    }
    if ((data->status & GLYDE_DRACHE_ROTATE_AROUND_PIVOT) != 0) {
        RotateAroundPivot(self);
    }
    GlydeDrache_TurnTowardHeading(self);
    GlydeDrache_CheckMapCollision(self);
    if (data->waitTimerData.waitTimer != 0) {
        data->waitTimerData.waitTimer--;
    }
    if (self->moveHeading != 0) {
        self->moveHeading--;
    }
}
