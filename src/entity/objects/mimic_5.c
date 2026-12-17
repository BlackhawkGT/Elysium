#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_macros.h"
#include "mimic.h"
#include "scalar_types.h"
#include "player_struct.h"
#include "world_functions.h"
#include "random.h"
#include "player_views.h"
#include "geetz_wingtip_trail_work.h"
#include "game_globals.h"
#include "fixed_point.h"
#include "event_scene.h"
#include "effects_small.h"
#include "callbacks_entity.h"
#include "scene_entity_functions.h"

/* 0x800EBEEC */
uint32_t Mimic_TakeDamage(Actor *self)
{
    uint32_t hit;
    int damage;
    int lifeLost;
    MimicData *data = MIMIC_DATA(self);
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        lifeLost = 0;
        if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            if (--data->hitsLeft <= 0) {
                data->hitsLeft = 4;
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
            lifeLost = damage;
        }
        if ((hit & 0x7000000) != 0) {
            data->moveHeading = data->hitHeading;
            if ((hit & 0x6000000) != 0) {
                self->step = 8;
                ENTITY_RESET_PHASE(self);
                self->tint = ENTITY_TINT_FLASH;
            }
            lifeLost = damage;
        }
        if (AddEntityLife(self, -lifeLost) != 0) {
            self->step = 9;
            ENTITY_RESET_PHASE(self);
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x800EF5F0 */
void Mimic_WaitForExamine(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MimicData *data = MIMIC_DATA(self);
    data->startWalk = 0;
    data->walkMode = 0;
    if (self->phase == 0) {
        self->phase++;
        self->animation = 11;
        data->playsAnimation = 1;
        *(signed char *)&self->parts[2].display |= PART_HIDDEN;
        *(signed char *)&self->parts[3].display |= PART_HIDDEN;
        *(signed char *)&self->parts[4].display |= PART_HIDDEN;
        *(signed char *)&self->parts[5].display |= PART_HIDDEN;
        data->status = -0x71;
    }
    if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(&g_playerEntity.position.coordinates,
                                                                             &self->position.coordinates)) +
                   384) > 768) {
        self->extraCollisionShapeCount = 0;
    } else {
        self->extraCollisionShapeCount = 1;
    }
    switch (self->variant) {
        case 3:
            if (ReadAreaSignal(data->areaSignal, 2) != 0) {
                goto hit;
            }
            if (IsPlayerExaminingEntity(self) != 0) {
                RaiseAreaSignal(data->areaSignal, 1);
            }
            break;
        case 4:
            if (ReadAreaSignal(data->areaSignal, 2) != 0) {
                goto hit;
            }
            if ((uint32_t)GetDistance3D(&self->position.coordinates, &g_playerEntity.position.coordinates) < 1024) {
                RaiseAreaSignal(data->areaSignal, 1);
            }
            break;
        default:
            if (IsPlayerExaminingEntity(self) == 0) {
                break;
            }
        hit:
            self->step = g_mimicWakeSteps[self->variant];
            ENTITY_RESET_PHASE(self);
            if (self->variant != 3) {
                self->parts[2].display &= ~PART_HIDDEN;
                self->parts[3].display &= ~PART_HIDDEN;
                self->parts[4].display &= ~PART_HIDDEN;
                self->parts[5].display &= ~PART_HIDDEN;
            }
            break;
    }
    QueueCollisionProbe(self, 1, 0, 0);
}

void Mimic_AbandonedMine_WaitForExamine(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MimicData *data = MIMIC_DATA(self);
    data->startWalk = 0;
    data->walkMode = 0;
    if (self->phase == 0) {
        self->phase++;
        self->animation = 11;
        data->playsAnimation = 1;
        *(signed char *)&self->parts[2].display |= PART_HIDDEN;
        *(signed char *)&self->parts[3].display |= PART_HIDDEN;
        *(signed char *)&self->parts[4].display |= PART_HIDDEN;
        *(signed char *)&self->parts[5].display |= PART_HIDDEN;
        data->status = -0x71;
    }
    if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(&g_playerEntity.position.coordinates,
                                                                             &self->position.coordinates)) +
                   384) > 768) {
        self->extraCollisionShapeCount = 0;
    } else {
        self->extraCollisionShapeCount = 1;
    }
    switch (self->variant) {
        case 3:
            if (ReadAreaSignal(data->areaSignal, 2) != 0) {
                goto hit;
            }
            if (IsPlayerExaminingEntity(self) != 0) {
                RaiseAreaSignal(data->areaSignal, 1);
            }
            break;
        case 4:
            if (ReadAreaSignal(data->areaSignal, 2) != 0) {
                goto hit;
            }
            if ((uint32_t)GetDistance3D(&self->position.coordinates, &g_playerEntity.position.coordinates) < 1024) {
                RaiseAreaSignal(data->areaSignal, 1);
            }
            break;
        default:
            if (IsPlayerExaminingEntity(self) == 0) {
                break;
            }
        hit:
            self->step = g_abandonedMineMimicWakeSteps[self->variant];
            ENTITY_RESET_PHASE(self);
            if (self->variant != 3) {
                self->parts[2].display &= ~PART_HIDDEN;
                self->parts[3].display &= ~PART_HIDDEN;
                self->parts[4].display &= ~PART_HIDDEN;
                self->parts[5].display &= ~PART_HIDDEN;
            }
            break;
    }
    QueueCollisionProbe(self, 1, 0, 0);
}
