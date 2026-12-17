#include "angles.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "carryable_actor_data.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "player.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "pig_carried.h"
#include "player_struct.h"
#include "sound_names.h"

/* 0x800ED344 */
void Pig_Variant1_InitFacingPlayer(Actor *self)
{
    LongVector rotated;
    WorldPoint *position;
    CarryableActorData *data = (CarryableActorData *)&self->data;
    Player *player = &g_player;
    if (self->state == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            RemoveActor(self);
            return;
        }
        ZeroWordRange(data, &self->data.words[7]);
        self->collisionShape = &g_pigVariant1CollisionShape;
        self->scale.x = 358;
        self->scale.y = 358;
        self->scale.z = 358;
        self->animation = 11;
        self->previousAnimation = ANIMATION_NONE;
        data->parentData.second.animationFrame = 0;
        RotateVectorY(&rotated, (short)player->rotation.heading, 0, 0, -1168);
        position = (WorldPoint *)&self->position;
        *position = *(WorldPoint *)&player->position;
        self->position.components.x.value += rotated.x;
        self->position.components.z.value += rotated.z;
        self->position.components.y.parts.units -= 115;
        self->rotation.heading = (player->rotation.heading + ANGLE_180) & ANGLE_MASK;
        self->state++;
    }
}

/* 0x800ED038 */
int Pig_TakeDamage(Actor *self)
{
    uint32_t hit;
    uint32_t damage;
    CarryableActorData *data = PIG_DATA(self);
    if ((data->headingData.bytes.status & (PIG_KNOCKED_FLYING | PIG_HURT)) != 0) {
        if (data->shooterFlagsData.hits.hitCooldown != 0) {
            data->shooterFlagsData.hits.hitCooldown--;
            goto fail;
        }
        data->headingData.bytes.status &= ~PIG_KNOCKED_FLYING;
        if (data->animationStartFrameData.animation.walkTimer >= 4) {
            goto fail;
        }
    }
    hit = data->parentData.collision.hit.flags;
    damage = hit & HIT_DAMAGE;
    switch (damage) {
        case 0:
            goto fail;
            break;
    }
    if ((hit & HIT_KNOCKDOWN) == 0 && (hit & HIT_STRENGTH_RESULT) != 0) {
        if (self->variant == 2) {
            goto fail;
        }
        if ((data->headingData.bytes.status & PIG_HURT) != 0) {
            goto fail;
        }
        data->headingData.bytes.status |= PIG_KNOCKED_FLYING | PIG_HURT;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
    }
    AddEntityLife(self, -damage);
    data->headingData.bytes.status |= PIG_HURT;
    if ((hit & (HIT_KNOCKDOWN | HIT_HEAVY)) != 0) {
        AdjustReputation(-300);
    } else if ((hit & HIT_FROM_PLAYER) != 0) {
        AdjustReputation(-500);
    }
    if ((data->headingData.bytes.status & PIG_KNOCKED_FLYING) != 0) {
        data->shooterFlagsData.hits.hitCooldown = 20;
    } else {
        data->shooterFlagsData.hits.hitCooldown = 9;
    }
    if (self->variant != 2) {
        data->animationStartFrameData.animation.walkTimer++;
    }
    return -1;
fail:
    return 0;
}

/* 0x800EA8EC */
void Pig_Carried(Actor *self)
{
    int release;
    LongVector throwVelocity;
    CarryableActorData *data = PIG_DATA(self);
    Player *player = &g_player;
    if (self->phase == 0) {
        self->animation = 10;
        data->animationStartFrameData.animation.animationStartFrame = 0;
        PlaySoundAt(SOUND_PIG_SQUEAL, &self->position.coordinates);
        data->timerData.timer = ((uint16_t)NEXT_RANDOM2() & 7) + 12;
        self->phase++;
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    if (data->timerData.timer-- == 0) {
        PlaySoundAt(SOUND_PIG_OINK, &self->position.coordinates);
        data->timerData.timer = ((uint16_t)NEXT_RANDOM2() & 7) + 12;
    }
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->headingData.bytes.status &= ~PIG_NO_HIT_SPHERE;
        if (release == 1) {
            PlaySoundAt(SOUND_PIG_SQUEAL, &self->position.coordinates);
            BuildOrientationFromVector(&throwVelocity, 0, -384, -1024);
            self->velocity.x = 0;
            self->velocity.y = (short)throwVelocity.y;
            self->velocity.z = (short)throwVelocity.z;
            data->headingData.bytes.status |= PIG_HURTS_ON_TOUCH;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
        }
        self->rotation.heading = player->rotation.heading;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->animation = 8;
        data->animationStartFrameData.animation.animationStartFrame = 0;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Pig_SlideAfterThrow(self);
    }
}
