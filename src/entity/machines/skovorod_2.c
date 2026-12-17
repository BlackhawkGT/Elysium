#include "skovorod.h"
#include "sound_names.h"
#include "flag_names.h"

/* 0x80051F74 */
void Skovorod_FloatAndTakeHits(Model *self)
{
    int result;
    SkovorodData *data = SKOVOROD_DATA(self);
    EntityPosition *playerPosition = &g_player.position.coordinates;
    uint32_t amount;
    uint32_t hit = data->hit.flags;

    amount = hit & HIT_DAMAGE;
    if (amount != 0 && data->hitCooldown == 0) {
        result = SOUND_ENEMY_HIT;
        self->tint = ENTITY_TINT_FLASH;
        if ((hit & HIT_HEAVY) != 0) {
            data->hitCooldown = 15;
            result = SOUND_ENEMY_HIT_HARD;
            if (self->step != 1) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
        }
        PlaySoundAt(result, &self->position.coordinates);
        result = AddEntityLife(self, -amount);
        if (result != 0) {
            data->defeated = 1;
        }
        switch (data->mode) {
            case 0:
                if (self->life <= (short)self->maxLife >> 2) {
                    amount = Skovorod_SpawnDamagedShipSmoke(self, g_skovorodDamagedShipSmokeSpots[0]);
                    data->spawnedModels[0] = amount;
                    data->mode = 1;
                }
                break;
            case 1:
                if (self->life <= (short)self->maxLife >> 3) {
                    amount = Skovorod_SpawnDamagedShipSmoke(self, g_skovorodDamagedShipSmokeSpots[1]);
                    data->spawnedModels[1] = amount;
                    amount = Skovorod_SpawnDamagedShipSmoke(self, g_skovorodDamagedShipSmokeSpots[2]);
                    data->spawnedModels[2] = amount;
                    data->mode = 2;
                }
                break;
            case 2:
                /* All three smoke plumes have already spawned. */
                break;
        }
    }
    if (data->hitCooldown != 0) {
        data->hitCooldown--;
    }
    g_skovorodRockSteps[self->step](self);
    self->velocity.y += self->acceleration.y;
    if (self->velocity.y > 32) {
        self->velocity.y = 32;
        self->acceleration.y = -2;
    }
    if (self->velocity.y < -32) {
        self->velocity.y = -32;
        self->acceleration.y = 2;
    }
    self->position.components.y.value += self->velocity.y * 4096;
    if (data->defeated != 0 && (playerPosition->x.value < -0x6400000 || playerPosition->x.value > 0 ||
                                playerPosition->z.value < -0x5000000 || playerPosition->z.value > WORLD_UNITS(128))) {
        ENTITY_START_STATE(self, 2);
    }
}
