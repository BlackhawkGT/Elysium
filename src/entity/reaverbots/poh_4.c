#include "frame_counter.h"
#include "ps1_libc.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "poh.h"
#include "poh_states.h"
#include "random.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "entity_animation_functions.h"
#include "reaverbot_functions.h"


/* 0x800EFCD0 */
void Poh_RiseFromGround(Actor *self)
{
    PohData *data = (PohData *)&self->data;
    switch (self->phase) {
        case 0:
            PlaySoundAt(SOUND_RISE_FROM_GROUND, &self->position.coordinates);
            self->phase++;
        case 1:
            self->scale.y += 16;
            if (self->scale.y >= 544) {
                self->phase++;
            }
            if ((g_frameCounter & 4) != 0) {
                Poh_SpawnSmokePuffRandomly(self);
            }
            break;
        case 2:
            self->scale.y -= 8;
            if (self->scale.y <= 512) {
                self->scale.y = 512;
                self->phase++;
                data->timer = 0;
            }
            if ((g_frameCounter & 4) != 0) {
                Poh_SpawnSmokePuffRandomly(self);
            }
            break;
        case 3:
            data->timer++;
            if (data->timer == 30) {
                self->phase++;
            }
            break;
        case 4:
            self->step = 1;
            self->phase = 0;
            self->subPhase = rand() & 0x1f;
            self->animation = 0;
            self->velocity.z = -72;
            data->status = 0;
            data->countdown = 55;
            break;
    }
}

/* 0x800F12F4 */
/* Callers pass their current distance, which this helper does not use. */
void Poh_PickMoveDirection(Actor *self, uint32_t unusedDistance)
{
    PohData *data = (PohData *)&self->data;
    uint16_t *direction;
    int random;
    direction = &data->partnerLink;
    data->timer = 120;
    ChooseRelativeMoveDirection(self, direction);
    random = rand();
    data->partnerLink |= (uint16_t)random & 1;
}

/* 0x800EFB14 */
void Poh_RunLargeFormStep(Actor *self)
{
    PohData *data = POH_DATA(self);
    uint8_t counter;
    uint32_t seed;
    int damageResult;
    if (self->headTurnData.counter != 600) {
        self->headTurnData.counter++;
    }
    if ((data->status & POH_NO_HIT_CAPSULES) == 0) {
        damageResult = Poh_ApplyDamage(self);
        if (damageResult == -1) {
            self->step = 5;
            self->phase = 0;
            self->animation = 4;
            self->velocity.z = 0;
            counter = data->hitCapsuleStep;
            data->status = 0;
            data->timer = 0;
            data->hitCapsuleStep = counter + 1;
        } else if ((data->status & (POH_STAGGERED | POH_FALLING)) == POH_STAGGERED) {
            self->step = 4;
            self->phase = 0;
            self->animation = 3;
        }
    }
    g_pohLargeFormSteps[self->step](self);
    if (self->step != 5) {
        data->countdown--;
        if (data->countdown == 0) {
            seed = NEXT_RANDOM2();
            data->countdown = (seed & 0x3f) + 106;
            PlaySoundAt(SOUND_POH_LARGE_IDLE, &self->position.coordinates);
        }
    }
    if ((data->status & POH_NO_HIT_CAPSULES) == 0) {
        SetPohHitCapsules(self, (uint32_t)data->hitCapsuleStep);
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, (uint32_t)self->subPhase);
        self->subPhase = 0;
    }
    AddShadow((struct EntityBody *)self, 96, 256, 0);
}

/* 0x800EC640 */
void Poh_Variant1_RunLargeFormStep(Actor *self)
{
    PohData *data = POH_DATA(self);
    uint8_t counter;
    uint32_t seed;
    int damageResult;
    if ((data->status & POH_NO_HIT_CAPSULES) == 0) {
        damageResult = Poh_ApplyDamage(self);
        if (damageResult == -1) {
            self->step = 5;
            self->phase = 0;
            self->animation = 4;
            self->velocity.z = 0;
            counter = data->hitCapsuleStep;
            data->status = 0;
            data->timer = 0;
            data->hitCapsuleStep = counter + 1;
        } else if ((data->status & (POH_STAGGERED | POH_FALLING)) == POH_STAGGERED) {
            self->step = 4;
            self->phase = 0;
            self->animation = 3;
        }
    }
    g_pohVariant1LargeFormSteps[self->step](self);
    if (self->step != 5) {
        data->countdown--;
        if (data->countdown == 0) {
            seed = NEXT_RANDOM2();
            data->countdown = (seed & 0x3f) + 106;
            PlaySoundAt(SOUND_POH_LARGE_IDLE, &self->position.coordinates);
        }
    }
    if ((data->status & POH_NO_HIT_CAPSULES) == 0) {
        SetPohHitCapsules(self, (uint32_t)data->hitCapsuleStep);
    }
    QueueCollisionBody(self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, (uint32_t)self->subPhase);
        self->subPhase = 0;
    }
    AddShadow((struct EntityBody *)self, 96, 256, 0);
}

/* 0x800F1008 */
uint32_t Poh_ApplyDamage(Actor *self)
{
    PohData *data = POH_DATA(self);
    signed char hitCount;
    int died;
    int damage;
    data->status &= ~POH_STAGGERED;
    damage = data->hit.flags & HIT_DAMAGE;
    if (((data->hit.flags & (HIT_TOUCH | HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) && (damage != 0)) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if ((data->status & POH_IGNORES_DAMAGE) == 0) {
            died = AddEntityLife(self, -damage);
            if (died != 0) {
                return 0xffffffff;
            }
            if (data->hitCount >= 0) {
                hitCount = data->hitCount + 1;
                data->hitCount = hitCount;
                if ((damage >= 32) || (hitCount >= 8)) {
                    data->hitCount = 240;
                    data->status |= POH_STAGGERED;
                }
            }
        }
        return 1;
    }
    return 0;
}

/* 0x800EC9D0 */
void Poh_Variant1_MoveByVariant(Actor *self)
{
    int floorResult;
    PohData *data = (PohData *)&self->data;
    g_pohVariant1MoveVariants[self->variant](self);
    floorResult = Poh_FollowFloor(self);
    if (floorResult == 2) {
        self->step = 6;
        self->phase = 0;
        data->status = 2;
    }
    if (floorResult == 1) {
        self->step = 3;
        self->phase = 0;
        data->status |= POH_FALLING;
        return;
    }
    GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
}
