#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "entity_helpers.h"
#include "random.h"
#include "bola_kon.h"
#include "bola_attack_tables.h"
#include "sound_names.h"
#include "boss_functions.h"
#include "entity_allocators.h"

/* 0x800F37B4 */
void Bola_Variant0_FollowerBurstFloorAndVanish(Actor *self)
{
    Unit *unit;
    uint32_t seed;
    BolaData *data = (BolaData *)&self->data;
    switch (self->phase) {
        case 0:
            data->status = 10;
            data->bobMode = 1;
            self->animation = 4;
            data->waitTimer = 60;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (--data->waitTimer == 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (self->subPhase == 0) {
                self->animation = 0;
                self->subPhase = 1;
            } else if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                ENTITY_START_PHASE(self, 3);
            }
            break;
        case 3:
            if (self->subPhase == 0) {
                self->subPhase = 1;
                self->animation = 10;
                PlaySoundAt(SOUND_BOLA_FLOOR_BURST_START, &self->position.coordinates);
                data->soundTimer = 24;
                data->status |= BOLA_NO_AIMING;
            } else {
                if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                    ENTITY_START_PHASE(self, 4);
                }
                if (--data->soundTimer == 0) {
                    PlaySoundAt(SOUND_BOLA_FLOOR_BURST, &self->position.coordinates);
                    data->soundTimer = 17;
                }
            }
            break;
        case 4:
            self->animation = 9;
            data->waitTimer = 0;
            data->ringCountData.signalWait = 1;
            ENTITY_START_PHASE(self, 5);
            data->damageTaken = 0;
        case 5:
            RaiseAreaSignal(data->areaSignal, 1);
            if (!((uint16_t)data->waitTimer & 3) && (unit = CreateStageUnit()) != 0) {
                unit->flags = 1;
                unit->type = 0xc;
                unit->variant = 0;
                unit->spawnFlags |= SPAWN_LATE_UPDATE;
                unit->position.x = self->position.components.x.parts.units;
                unit->position.y = self->position.components.y.parts.units - 32;
                unit->position.z = self->position.components.z.parts.units;
                unit->spawn.settings.spawnSetting = self->subPhase;
                NEXT_RANDOM2();
                unit->spawn.settings.spawnSetting2 = g_bolaFloorBurstSizes[g_randomSeed & 0xf];
            }
            seed = NEXT_RANDOM2();
            self->subPhase = ((seed & 0xf) + self->subPhase) & 0x7f;
            --data->waitTimer;
            if ((ReadAreaSignal(data->areaSignal, 2) & 0x100) && --data->ringCountData.signalWait == 0) {
                self->animation = 11;
                ENTITY_START_PHASE(self, 6);
            }
            if (--data->soundTimer == 0) {
                PlaySoundAt(SOUND_BOLA_FLOOR_BURST, &self->position.coordinates);
                data->soundTimer = 17;
            }
            break;
        case 6:
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                data->bobMode = 1;
                self->animation = 8;
                ENTITY_START_PHASE(self, 7);
            }
            break;
        case 7:
            if (self->subPhase == 0) {
                if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                    self->animation = 4;
                    data->waitTimer = 60;
                    self->subPhase = 1;
                }
            } else if (--data->waitTimer == 0) {
                data->status = 0x4e;
                data->bobMode = 1;
                Bola_StartMotion1WithSound(self, data);
                data->status = data->status & ~BOLA_NO_HIT_SHAPES | BOLA_HARMLESS;
                ENTITY_START_PHASE(self, 8);
            }
            break;
        case 8:
            if (Bola_FadeOutParts(self, data) != 0) {
                data->isBoss = 3;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    TurnEntityTowardPoint(self, (const EntityPosition *)&g_playerPosX, 128);
}

uint8_t g_bolaFloorBurstSizes[16] = {
    16, 24, 8, 24, 24, 8, 24, 4, 24, 8, 24, 24, 8, 24, 24, 16,
};
