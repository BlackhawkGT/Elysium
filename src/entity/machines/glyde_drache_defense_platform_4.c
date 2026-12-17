#include "angles.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "scalar_types.h"

/* 0x800F4220 */
void GlydeDrache_AimAndFire(Model *self, GlydeDracheData *state)
{
    EntityPosition target = {0}; /* original stack */
    int distance;
    int angle;
    int angleDelta;
    target.x.parts.units = self->travelHeadingData.targetX;
    target.z.parts.units = self->targetZData.targetZ;
    distance = GetDistanceXZ(&self->position.coordinates, &target);
    angle = GetHeadingTo(&target, &self->position.coordinates);
    angleDelta = ShortestAngleDelta12(self->rotation.heading, angle);
    switch (self->variant & 0xf) {
        case 0:
            if (state->fireTimer == 0) {
                if (state->waitTimerData.turning.countdown == 0 && (unsigned)(angleDelta + 384) < 768 &&
                    distance <= 1300) {
                    state->fireTimer = self->spawn.settings.spawnSetting2 << 2;
                    return;
                }
            } else {
                if ((state->fireTimer & 3) == 0) {
                    GlydeDrache_SpawnGlydeBomb(self, self->velocity.z >> 2);
                }
                if (--state->fireTimer == 0) {
                    state->waitTimerData.turning.countdown = 150;
                    state->moveFlags &= ~8;
                }
            }
            break;
        case 1:
            if ((unsigned)(angleDelta + 768) < 1536 && distance <= 1024) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
        case 2:
            GlydeDrache_UpdateAttackTimer((uint8_t *)self, state, distance, angleDelta);
            return;
    }
}
