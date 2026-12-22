#include "angles.h"
#include "audio_listener.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machines_small.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "scalar_types.h"
#include "shoebafun.h"
#include "shoebafun_steps.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

/* 0x800F0A04 */
void Shoebafun_Init(Actor *self, ShoebafunData *data)
{
    uint16_t coordinate;
    int modelAttached;
    int16_t coordinateZ;
    modelAttached = AttachEntityModelVariant(self, &self->statsRow);
    if (modelAttached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->collisionShape = &g_shoebafunCollisionShape;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->scale.x = 0;
    self->scale.y = 0;
    self->scale.z = 0;
    self->animation = 0;
    self->animationPose = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->flags &= ~ENTITY_VISIBLE;
    coordinate = self->previousPosition.x.parts.units;
    data->hit.x = coordinate;
    coordinateZ = self->previousPosition.z.parts.units;
    coordinate = coordinateZ;
    data->hit.flags = 0;
    data->hit.z = coordinate;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F11D8 */
void Shoebafun_SinkIntoGround(Actor *self, ShoebafunData *data)
{
    if (self->phase == 0) {
        data->timer = 16;
        self->phase++;
    }
    data->timer--;
    if (data->timer == 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
    self->scale.y = (uint16_t)data->timer * 32 + 16;
    self->scale.z = (uint16_t)data->timer * 32 + 16;
}

/* 0x800F0AF0 */
void Shoebafun_WaitForPlayer(Actor *self)
{
    int playerSnapped;
    uint16_t heading;
    Player *player = &g_player;
    if (self->phase == 0) {
        self->animation = 0;
        self->animationPose = 0;
        self->flags &= ~ENTITY_VISIBLE;
        self->scale.x = 0;
        self->scale.y = 0;
        self->scale.z = 0;
        self->phase++;
        return;
    }
    playerSnapped = SnapPlayerToActorIfNear(self, 64, 1);
    if (playerSnapped != 0) {
        PlaySoundAt(SOUND_SHOEBAFUN_GRAB, &self->position.coordinates);
        heading = player->rotation.heading;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        self->rotation.heading = heading;
    }
}

/* 0x800F0AB4 */
void Shoebafun_RunStep(Actor *self, ShoebafunData *data)
{
    g_shoebafunTrapSteps[self->step](self, data);
}

/* 0x800F11B4 */
void Shoebafun_ReleasePlayer(Actor *self)
{
    if ((signed char)self->animationStatus == -1) {
        self->scale.x = 0;
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0D5C */
void Shoebafun_TryToCatchPlayer(Actor *self)
{
    Player *player = &g_player;
    if (self->phase == 0) {
        if (player->action == 0xe || player->action == 0xf) {
            self->step = 5;
            ENTITY_RESET_PHASE(self);
        } else if (player->action != 0x11) {
            self->phase++;
        }
    } else if (SnapPlayerToActorIfNear(self, 64, 0) != 0) {
        self->animation = 1;
        self->animationPose = 0;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    } else if ((signed char)player->airborne == 0) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0B90 */
void Shoebafun_RiseFromGround(Actor *self, ShoebafunData *data)
{
    Unit *particle;
    Player *player = &g_player;
    if (self->phase == 0) {
        self->flags |= ENTITY_VISIBLE;
        data->timer = 16;
        self->phase++;
    }
    data->timer--;
    if (data->timer == 0) {
        if (player->action == 0x11) {
            player->actionStep++;
            self->animation = 1;
            self->animationPose = 0;
            self->step = 3;
        } else {
            self->step = 2;
        }
        ENTITY_RESET_PHASE(self);
    }
    particle = CreateStageUnit();
    if (particle != 0) {
        particle->flags = 1;
        particle->type = 0x14;
        particle->spawnFlags |= 6;
        particle->variant = 0;
        particle->position.x =
            ((short)*(rcossin_tbl + (NEXT_RANDOM2() & 0xfff) * 2 + 1) >> 6) + self->position.components.x.parts.units;
        particle->position.y = self->position.components.y.parts.units - (NEXT_RANDOM2() & 0x7f);
        particle->position.z =
            ((short)rcossin_tbl[(NEXT_RANDOM2() & 0xfff) * 2] >> 6) + self->position.components.z.parts.units;
    }
    self->scale.y = 528 - (uint16_t)data->timer * 32;
    self->scale.z = 528 - (uint16_t)data->timer * 32;
}

CollisionShape g_shoebafunCollisionShape = { -48, 48, -96, 0, -48, 48 };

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
        HoldPlayerUntilMashedFree(self, &data->mashesLeft, (signed char)self->animationFrame > 5) != 0) {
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

extern void (*g_shoebafunStates[])(Actor *self, ShoebafunData *data);

/* 0x800F08F0 */
void UpdateShoebafun(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_shoebafunStates[self->state](self, SHOEBAFUN_DATA(self));
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, (int)(signed char)self->animationPose);
        } else {
            StepPrimaryAnimation(self);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, (self->scale.x * 3 >> 4), 256, 0);
    }
}
