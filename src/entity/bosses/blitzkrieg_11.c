#include "entity_views.h"
#include "blitzkrieg.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_helpers.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "random.h"
#include "scalar_types.h"
#include "servbot_mole.h"
#include "sound_names.h"
#include "state_tables.h"
#include "zimmerman_glyde_gun.h"

/* 0x800F068C */
void Blitzkrieg_Guard(Actor *self)
{
    uint32_t seed;
    switch (self->phase) {
        case 0:
            g_blitzkriegData->soundTimer = 0;
            PlaySoundAt(SOUND_BLITZKRIEG_GUARD_START, &self->position.coordinates);
            self->spawn.settings.spawnSetting3 |= 1;
            g_blitzkriegData->motionKind = 1;
            g_blitzkriegData->statusData.status |= BLITZKRIEG_HIT_SHAPES_OFF;
            g_blitzkriegData->statusData.status &= ~BLITZKRIEG_CANNOT_STAGGER;
            self->animation = 8;
            self->phase++;
            return;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 9;
                seed = NEXT_RANDOM2();
                g_blitzkriegData->extra.timer = (seed & 0x1f) + 30;
                self->phase++;
                return;
            }
            break;
        case 2:
            TurnEntityToward((struct EntityBody *)self, g_blitzkriegData->headingToPlayer, self->turnSpeed);
            if (g_blitzkriegData->soundTimer != 0) {
                g_blitzkriegData->soundTimer--;
            }
            if ((self->spawn.settings.spawnSetting4 & 2) != 0) {
                if (g_blitzkriegData->soundTimer == 0) {
                    seed = NEXT_RANDOM2();
                    if ((seed & 1) != 0) {
                        PlaySoundAt(0x2fd, &self->position.coordinates);
                    } else {
                        PlaySoundAt(0x2fe, &self->position.coordinates);
                    }
                    seed = NEXT_RANDOM2();
                    g_blitzkriegData->soundTimer = (seed & 0x1f) + 60;
                }
                seed = NEXT_RANDOM2();
                g_blitzkriegData->extra.timer = (seed & 0x1f) + 30;
            } else if (Blitzkrieg_IsPlayerNearOrOffFloor(self) != 0) {
                seed = NEXT_RANDOM2();
                g_blitzkriegData->extra.timer = (seed & 0x1f) + 30;
            }
            if (--g_blitzkriegData->extra.timer == 0 || (g_blitzkriegData->statusData.status & 4) == 0) {
                self->spawn.settings.spawnSetting3 &= 0xfe;
                self->animation = 10;
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((self->animationStatus & 8) != 0) {
                self->spawn.settings.spawnSetting3 &= 0xfe;
                g_blitzkriegData->motionKind = 0;
                g_blitzkriegData->statusData.status &= ~BLITZKRIEG_HIT_SHAPES_OFF;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800F46B0 */
int Blitzkrieg_SnapToTargetPoint(Actor *self)
{
    int speed;
    if (self->velocity.z < 0) {
        speed = -self->velocity.z;
    } else {
        speed = self->velocity.z;
    }
    if ((uint32_t)((self->position.components.x.value >> 12) - g_blitzkriegData->targetX * 16 + speed) <
            (uint32_t)(speed * 2) &&
        (uint32_t)((self->position.components.z.value >> 12) - g_blitzkriegData->targetZ * 16 + speed) <
            (uint32_t)(speed * 2)) {
        self->position.components.x.value = g_blitzkriegData->targetX << 16;
        self->position.components.z.value = g_blitzkriegData->targetZ << 16;
        return 1;
    }
    return 0;
}
