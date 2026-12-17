#include "glyde_tank_movement.h"
#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "random.h"
#include "scalar_types.h"
#include "tanks.h"

/* 0x800ED964 */
void GlydeTank_FaceTargetUntilClose(Actor *self)
{
    GlydeTankData *data;
    EntityBody *target;
    int distance;
    data = GLYDE_TANK_DATA(self);
    distance = GlydeTank_FindNearestTarget(self, &target);
    switch (self->phase) {
        case 0:
            self->animation = 0;
            self->acceleration.z = -8;
            data->actionFlags = 1;
            data->moveFlags = (data->moveFlags & 0x3e) | 1;
            ENTITY_START_PHASE(self, 1);
            data->attackStage = 0;
        case 1: {
            int headingToTarget;
            int timer;
            headingToTarget = GetHeadingTo(&target->position.coordinates, &self->position.coordinates);
            if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, headingToTarget) + 768) >= ANGLE_135) {
                timer = data->waitTimer - 1;
                data->waitTimer = timer;
                if (((uint32_t)timer << 24) == 0) {
                    data->targetHeading = headingToTarget;
                    NEXT_RANDOM2();
                    data->deathTimer = g_glydeTankTurnRates[g_randomSeed & 0xf];
                    ENTITY_START_PHASE(self, 2);
                }
            } else {
                NEXT_RANDOM2();
                data->waitTimer = g_calbaniaBaseFrontGlydeTankWaitTimes[g_randomSeed & 0xf];
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            break;
        }
        case 2:
            if (TurnAndMoveTowardHeading(self, 0, (signed char)data->deathTimer) != 0) {
                ENTITY_START_PHASE(self, 1);
            }
            break;
    }
    if (ApproachHorizontalSpeed((struct EntityBody *)self, 0) != 0) {
        self->velocity.z = 0;
    }
    GlydeTank_PlayMoveSound(self, data);
    if (distance < 6000) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

uint8_t g_calbaniaBaseFrontGlydeTankWaitTimes[16] = {
    60, 45, 60, 75, 60, 45, 60, 75, 45, 60, 30, 60, 75, 60, 30, 60,
};
