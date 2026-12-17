#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "player_struct.h"
#include "random.h"
#include "angles.h"
#include "scalar_types.h"
#include "servbot_mole.h"
#include "world_units.h"
#include "sound_names.h"

/* 0x800F5AA0 */
void ServbotMole_LeapAtPlayer(Actor *self)
{
    EntityPosition target;
    switch (self->phase) {
        case 0:
            PlaySoundAt(SOUND_SERVBOT_MOLE_LUNGE, &self->position.coordinates);
            PlaySoundAt(g_servbotMoleVoices[NEXT_RANDOM2() & 3] + 0x2ff, &self->position.coordinates);
            self->turnSpeed = 48;
            self->velocity.z = -512;
            self->acceleration.x = 0;
            self->acceleration.y = 20;
            self->acceleration.z = -20;
            self->phase++;
            self->subPhase = 0;
            g_servbotMoleData->timer = 20;
        case 2:
            if ((self->engineFlags & ENGINE_OUT_OF_VIEW) != 0) {
                NEXT_RANDOM2();
                target.x.value = g_player.position.components.x.value + ((g_randomSeed & 0x1ff) - 256) * 0x10000;
                target.y.value = g_player.position.components.y.value + (((g_randomSeed >> 9) & 0x1ff) - 384) * 0x10000;
                target.z.value =
                    g_player.position.components.z.value + (((g_randomSeed >> 18) & 0x1ff) - 256) * 0x10000;
            } else {
                target.x.value = g_player.position.components.x.value;
                target.y.value = g_player.position.components.y.value - WORLD_UNITS(128);
                target.z.value = g_player.position.components.z.value;
            }
            self->rotation.heading = GetHeadingTo(&target, &self->position.coordinates);
            self->velocity.y =
                CalcArcSpeedY(&self->position.coordinates, &target, -self->velocity.z, self->acceleration.y, -1);
            self->airborne = 1;
            g_servbotMoleData->timer = 1;
            self->phase++;
        case 3:
            self->rotation.pitch = 0;
            self->velocity.y += self->acceleration.y;
            MoveEntityByRotation((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            if (g_servbotMoleData->timer != 0) {
                g_servbotMoleData->timer--;
            } else {
                self->rotation.pitch = GetPitchTo(&self->previousPosition, &self->position.coordinates) + ANGLE_180;
            }
            if (TestEntityMapCollision((EntityBody *)self) != 0) {
                g_servbotMoleData->statusData.status |= 3;
                self->step = 9;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if ((g_servbotMoleData->hit.flags & HIT_TOUCH) != 0) {
        g_servbotMoleData->statusData.status |= 3;
        self->step = 9;
        ENTITY_RESET_PHASE(self);
    }
}
