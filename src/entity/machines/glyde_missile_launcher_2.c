#include "entity.h"
#include "game_functions.h"
#include "machine_functions.h"
#include "models_misc.h"
#include "random.h"
#include "entity_allocators.h"
#include "main_resource_bits.h"

/* 0x800F6A00 */
void GlydeMissileLauncher_FireWaves(Model *self)
{
    GlydeMissileWave *wave;
    int remaining;
    uint32_t pitchRandom;
    uint32_t headingRandom;
    Model *missile;
    uint32_t flag;
    MissileLauncherData *data = (MissileLauncherData *)&self->data;
    wave = data->wave;
    switch (self->step) {
        case 0:
            data->shotsLeft = wave->shots;
            self->step = 1;
        case 1:
            missile = CreateStageModel();
            if (missile != 0) {
                missile->flags = 1;
                missile->type = 0x24;
                missile->subtype = 0;
                missile->variant = g_glydeMissileLauncherMissileVariants[data->nextVariant];
                missile->spawnFlags |= 2;
                missile->position.components.x.value = self->position.components.x.value;
                missile->position.components.y.value = self->position.components.y.value - 0x1000000;
                missile->position.components.z.value = self->position.components.z.value;
                pitchRandom = NEXT_RANDOM2();
                missile->rotation.pitch = -((uint16_t)pitchRandom & 0xff);
                headingRandom = NEXT_RANDOM2();
                missile->rotation.heading = ((uint16_t)headingRandom & 0x1ff) + 769;
                flag = data->shotsLeft + 0x17;
                ClearStageFlag(flag);
                TrackCountingSpawn(missile, (short)flag);
                data->nextVariant = (data->nextVariant + 1) & 0xf;
            }
            remaining = data->shotsLeft - 1;
            data->shotsLeft = remaining;
            if ((uint8_t)remaining == 0) {
                data->waveTimer = wave->waitFlags & 0x7fff;
                self->step = 3;
            } else {
                data->waveTimer = (uint16_t)wave->shotInterval;
                self->step = 2;
            }
            break;
        case 2:
            data->waveTimer--;
            if (data->waveTimer == 0) {
                self->step = 1;
            }
            break;
        case 3:
            data->waveTimer--;
            if (data->waveTimer == 0) {
                self->step = 4;
            }
            break;
        case 4:
            if ((short)wave->waitFlags < 0) {
                data->wave = &g_glydeMissileLauncherWaves[9];
            } else {
                data->wave = data->wave + 1;
            }
            self->step = 0;
    }
    self->velocity.y += self->acceleration.y;
    if (self->velocity.y > 64) {
        self->velocity.y = 64;
        self->acceleration.y = -2;
    }
    if (self->velocity.y < -64) {
        self->velocity.y = -64;
        self->acceleration.y = 2;
    }
    self->position.components.y.value += self->velocity.y * 4096;
}

uint8_t g_glydeMissileLauncherMissileVariants[16] = { 2, 0, 2, 1, 0, 1, 2, 1, 1, 2, 2, 0, 2, 1, 0, 0 };
