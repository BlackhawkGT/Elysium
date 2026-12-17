#include "frame_counter.h"
#include "angles.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machines_small.h"
#include "player_struct.h"
#include "shoebafun.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F0E08 */
void Shoebafun_HoldPlayer(Actor *self, ShoebafunData *data)
{
    short sphereCenter[3];
    Unit *particle;
    uint32_t angle;
    Player *player = &g_player;
    switch (self->phase) {
        case 0:
            self->scale.x = 528;
            self->phase++;
            break;
        case 1:
            if ((signed char)self->animationFrame == 7) {
                PlaySoundAt(SOUND_SHOEBAFUN_BITE, &self->position.coordinates);
                self->phase++;
            }
            break;
        case 2:
            if ((signed char)self->animationStatus == -1) {
                data->mashesLeft = 32;
                self->phase++;
            }
            break;
        case 3:
            angle = (g_frameCounter & 0xf) << 8;
            self->scale.x = (rcossin_tbl[angle * 2] >> 8) + 528;
            self->scale.y = (*(rcossin_tbl + angle * 2 + 1) >> 8) + 528;
            self->scale.z = (rcossin_tbl[angle * 2] >> 8) + 528;
            if (player->life > 0) {
                if ((g_frameCounter & 3) == 0)
                    AdjustEntityLife(&g_player, -1);
            } else {
                uint32_t playerHeading = player->rotation.heading & ANGLE_MASK;
                sphereCenter[0] = self->position.components.x.parts.units - (rcossin_tbl[playerHeading * 2] >> 8);
                sphereCenter[1] = self->position.components.y.parts.units;
                sphereCenter[2] =
                    self->position.components.z.parts.units - (*(rcossin_tbl + playerHeading * 2 + 1) >> 8);
                data->hit.x = sphereCenter[0] - (rcossin_tbl[playerHeading * 2] >> 7);
                data->hit.z = sphereCenter[2] - (*(rcossin_tbl + playerHeading * 2 + 1) >> 7);
                data->hit.flags = 0;
                AddHitSphere(sphereCenter, &data->hit, (uint32_t)self->index << 24 | 0x40000c, (HIT_BODY | 1));
            }
            break;
    }
    if (player->action == 0xe || player->action == 0xf ||
        Shoebafun_HoldPlayerUntilMashedFree(self, &data->mashesLeft, (signed char)self->animationFrame > 5) != 0) {
        self->animation = 2;
        self->animationPose = 13 - self->animationPose;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
        return;
    }
    if (self->phase == 3 && (g_frameCounter & 8)) {
        PlaySoundAt(SOUND_SHOEBAFUN_CHEW, &self->position.coordinates);
        particle = CreateCommonUnit();
        if (particle != 0) {
            particle->flags = 1;
            particle->type = 3;
            particle->spawnFlags |= 6;
            particle->variant = 0x18;
            angle = (self->rotation.heading - ANGLE_90) & ANGLE_MASK;
            particle->position.x = self->position.components.x.parts.units - (rcossin_tbl[angle * 2] >> 6);
            particle->position.y = self->position.components.y.parts.units - 80;
            particle->position.z = self->position.components.z.parts.units - (*(rcossin_tbl + angle * 2 + 1) >> 6);
            particle->spawn.values.spawnValue = angle;
        }
        particle = CreateCommonUnit();
        if (particle != 0) {
            particle->flags = 1;
            particle->type = 3;
            particle->spawnFlags |= 6;
            particle->variant = 0x18;
            angle = (self->rotation.heading + ANGLE_90) & ANGLE_MASK;
            particle->position.x = self->position.components.x.parts.units - (rcossin_tbl[angle * 2] >> 6);
            particle->position.y = self->position.components.y.parts.units - 80;
            particle->position.z = self->position.components.z.parts.units - (*(rcossin_tbl + angle * 2 + 1) >> 6);
            particle->spawn.values.spawnValue = angle;
        }
    }
}
