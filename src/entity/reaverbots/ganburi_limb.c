#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "electric_ball.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "ganburi.h"
#include "ganburi_limb_callbacks.h"
#include "ganburi_limb_steps.h"
#include "hit_record.h"
#include "menu_data.h"
#include "models_misc.h"
#include "models_props.h"
#include "packet_tags.h"
#include "player.h"
#include "player_data.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "sera.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

/* 0x800F3438 */
void GanburiLimb_Die(Model *self)
{
    int step;
    GanburiLimbData *data = GANBURI_LIMB_DATA(self);
    Model *explosion;
    step = self->step;
    self->tint = ENTITY_TINT_FLASH;
    switch (step) {
        case 0:
            self->step = 1;
            data->phaseTimer = 0;
        case 1:
            GANBURI_DATA(data->body)->limbs &= ~(1U << self->variant);
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            self->step++;
            data->strikeTimer = 20;
            explosion = CreateCommonModel();
            if (explosion != 0) {
                explosion->flags = 1;
                explosion->type = 8;
                explosion->variant = 0;
                explosion->spawnFlags |= 2;
                explosion->position.components.x.parts.units = self->position.components.x.parts.units;
                explosion->position.components.y.parts.units = self->position.components.y.parts.units;
                explosion->position.components.z.parts.units = self->position.components.z.parts.units;
                explosion->spawn.values.spawnValue = 0x50;
                explosion->spawn.values.spawnValue2 = data->strikeTimer;
            }
            break;
        case 2:
            break;
        default:
            return;
    }
    if ((data->strikeTimer & 1) != 0) {
        self->tint = 0x4214;
    }
    data->strikeTimer--;
    if (data->strikeTimer == 0) {
        RemoveModel(self);
    }
}

/* 0x800F2968 */
void GanburiLimb_FlyOut(Model *self)
{
    int velocityY;
    int velocityZ;
    int oldVelocityZ;
    velocityY = self->velocity.y;
    velocityY += self->acceleration.y;
    velocityZ = self->velocity.z;
    oldVelocityZ = velocityZ;
    velocityZ += self->acceleration.z;
    if (((velocityZ ^ oldVelocityZ) & 0x80000000) != 0) {
        velocityY = 0;
        velocityZ = 0;
        self->travelHeadingData.homeX = self->position.components.x.parts.units;
        self->targetZData.homeY = self->position.components.y.parts.units;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        self->moveHeading = self->position.components.z.parts.units;
    }
    self->velocity.y = (short)velocityY;
    self->velocity.z = (short)velocityZ;
    MoveEntityLocal((struct EntityBody *)self, 0, velocityY, velocityZ);
}

/* 0x800F29EC */
void GanburiLimb_HoverNearBody(Model *self)
{
    GanburiLimbData *data = GANBURI_LIMB_DATA(self);
    Actor *body;
    int swing;
    int rise;
    body = data->body;
    switch ((uint8_t)self->phase) {
        case 0:
            self->phase++;
            data->strikeFrames = (rand() & 0xf) + 16;
            self->pitchAcceleration = 4096 / (47 + (rand() & 0x3f));
            self->position.components.x.parts.units = self->travelHeadingData.homeX;
            self->turnAcceleration = 0;
            self->position.components.y.parts.units = self->targetZData.homeY;
            self->position.components.z.parts.units = self->moveHeading;
            self->turnSpeed = (body->rotation.heading - self->rotation.heading) >> 3;
            self->pitchSpeed = -self->rotation.pitch >> 3;
        case 1:
            self->turnAcceleration = (int16_t)self->turnAcceleration + (int16_t)self->pitchAcceleration;
            if (GANBURI_DATA(body)->limbsReadyToReturn != 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                return;
            }
            if ((int16_t)self->turnAcceleration > 4032) {
                swing = g_ganburiLimbHitPatternStarts[GANBURI_DATA(body)->limbs];
                swing += rand() & 7;
                if (((uint8_t *)g_ganburiLimbHitPatterns)[swing] == 0) {
                    self->turnAcceleration = 0;
                    self->phase = 0;
                } else {
                    self->step++;
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
    }
    if (body->rotation.heading != self->rotation.heading) {
        self->rotation.heading += self->turnSpeed;
    }
    if (self->rotation.pitch != 0) {
        self->rotation.pitch += (int16_t)self->pitchSpeed;
    }
    swing = (int16_t)self->turnAcceleration;
    swing = (*(rcossin_tbl + (swing & 0xfff) * 2) * data->strikeFrames) >> 12;
    rise = swing;
    switch ((uint8_t)self->variant) {
        case 0:
            swing = -swing;
            rise = -rise;
            break;
        case 1:
            swing = -swing;
            break;
        case 2:
            rise = -swing;
            break;
    }
    self->position.components.y.parts.units = self->targetZData.homeY + rise;
    if ((body->rotation.heading & 0x400) == 0) {
        self->position.components.x.parts.units = self->travelHeadingData.homeX - swing;
    } else {
        self->position.components.z.parts.units = self->moveHeading - swing;
    }
}

/* 0x800F2C8C */
void GanburiLimb_StrikeAtPlayer(Model *self)
{
    Actor *body;
    GanburiLimbData *data;
    const EntityPosition *playerPosition;
    Player *player;
    signed char timer;
    int strikeFrames;
    int x;
    int y;
    int z;
    body = GANBURI_LIMB_DATA(self)->body;
    data = GANBURI_LIMB_DATA(self);
    switch (self->phase) {
        case 0:
            self->phase++;
        case 1:
            self->phase++;
        case 2:
            self->phase++;
            playerPosition = &g_player.position.coordinates;
            strikeFrames = GetDistanceXZ(&self->position.coordinates, playerPosition);
            if (strikeFrames >= 1024) {
                strikeFrames = 1023;
            }
            strikeFrames = g_ganburiLimbStrikeFrames[strikeFrames >> 6];
            data->strikeTimer = (uint8_t)strikeFrames;
            data->strikeFrames = (uint8_t)strikeFrames;
            player = &g_player;
            y = self->position.components.y.parts.units + 110;
            x = self->position.components.x.parts.units - player->position.components.x.parts.units;
            z = self->position.components.z.parts.units - player->position.components.z.parts.units;
            if ((body->rotation.heading & 0x400) == 0) {
                x += (rand() & 0x7f) - 64;
                if (x < -96) {
                    x = -96;
                } else if (x > 96) {
                    x = 96;
                }
                if ((body->rotation.heading & 0x800) == 0) {
                    if (z <= -64) {
                        z = -64;
                    } else if (z > 2560) {
                        self->step++;
                        ENTITY_RESET_PHASE(self);
                        GANBURI_DATA(body)->limbsReadyToReturn |= 1U << self->variant;
                        return;
                    }
                } else {
                    if (z >= 64) {
                        z = 64;
                    } else if (z < -2560) {
                        self->step++;
                        ENTITY_RESET_PHASE(self);
                        GANBURI_DATA(body)->limbsReadyToReturn |= 1U << self->variant;
                        return;
                    }
                }
            } else {
                z += (rand() & 0x7f) - 64;
                if (z < -96) {
                    z = -96;
                } else if (z > 96) {
                    z = 96;
                }
                if ((body->rotation.heading & 0x800) == 0) {
                    if (x <= -64) {
                        x = -64;
                    } else if (x > 2560) {
                        self->step++;
                        ENTITY_RESET_PHASE(self);
                        GANBURI_DATA(body)->limbsReadyToReturn |= 1U << self->variant;
                        return;
                    }
                } else {
                    if (x >= 64) {
                        x = 64;
                    } else if (x < -2560) {
                        self->step++;
                        ENTITY_RESET_PHASE(self);
                        GANBURI_DATA(body)->limbsReadyToReturn |= 1U << self->variant;
                        return;
                    }
                }
            }
            SetGanburiLimbDeceleration(self, x, y, z, strikeFrames);
            self->pitchSpeed = self->acceleration.x;
            self->turnSpeed = self->acceleration.y;
            self->pitchAcceleration = self->acceleration.z;
            data->phaseTimer = 1;
            PlaySoundAt(SOUND_GANBURI_LIMB_STRIKE, &self->position.coordinates);
        case 3:
            MoveGanburiLimbDecelerating(self);
            timer = data->strikeTimer - 1;
            data->strikeTimer = timer;
            if (timer == 0) {
                self->phase++;
                data->strikeTimer = 8;
                self->acceleration.x = self->velocity.x >> 3;
                self->acceleration.y = self->velocity.y >> 3;
                self->acceleration.z = self->velocity.z >> 3;
            }
            break;
        case 4:
            MoveGanburiLimbDecelerating(self);
            timer = data->strikeTimer - 1;
            data->strikeTimer = timer;
            if (timer == 0) {
                self->phase++;
            }
            break;
        case 5:
            self->phase++;
            data->strikeTimer = data->strikeFrames;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.x = -self->pitchSpeed;
            self->acceleration.y = -self->turnSpeed;
            self->acceleration.z = -self->pitchAcceleration;
        case 6:
            MoveGanburiLimbDecelerating(self);
            timer = data->strikeTimer - 1;
            data->strikeTimer = timer;
            if (timer == 0) {
                self->phase++;
                data->strikeTimer = 8;
                data->phaseTimer = 4;
                self->acceleration.x = self->velocity.x >> 3;
                self->acceleration.y = self->velocity.y >> 3;
                self->acceleration.z = self->velocity.z >> 3;
            }
            break;
        case 7:
            MoveGanburiLimbDecelerating(self);
            timer = data->strikeTimer - 1;
            data->strikeTimer = timer;
            if (timer == 0) {
                self->step--;
                ENTITY_RESET_PHASE(self);
                self->position.components.x.parts.units = self->travelHeadingData.homeX;
                self->position.components.y.parts.units = self->targetZData.homeY;
                self->position.components.z.parts.units = self->moveHeading;
            }
            break;
    }
}

/* 0x800F26B4 */
void GanburiLimb_Init(Model *self)
{
    Actor *owner;
    EntityStats *stats;
    PartPosition *partPosition;
    GanburiLimbData *data;
    owner = GANBURI_LIMB_DATA(self)->body;
    data = GANBURI_LIMB_DATA(self);
    if (AttachEntityModelVariant(self, 0) == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    ENTITY_START_STATE(self, 1);
    self->collisionShape = &g_ganburiLimbCollisionShape;
    stats = VariantStatsOf(self->type);
    self->life = self->maxLife = stats->life << 2;
    ZeroWordRange(&data->strikeTimer, &self->data.words[3]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    partPosition = GetModelPartPosition(data->body, self->variant + 1);
    self->position.components.x.parts.units = partPosition->x;
    self->position.components.y.parts.units = partPosition->y;
    self->position.components.z.parts.units = partPosition->z;
    switch (self->variant) {
        case 0:
            self->rotation.pitch = -ANGLE_45;
            self->rotation.heading = owner->rotation.heading + ANGLE_90;
            self->rotation.roll = 85;
            self->velocity.y = -160;
            self->velocity.z = -160;
            self->velocity.x = 0;
            self->acceleration.y = 10;
            self->acceleration.z = 10;
            break;
        case 1:
            self->rotation.pitch = ANGLE_45;
            self->rotation.heading = owner->rotation.heading + ANGLE_90;
            self->rotation.roll = 85;
            self->velocity.x = 0;
            self->velocity.y = 160;
            self->velocity.z = -160;
            self->acceleration.y = -10;
            self->acceleration.z = 10;
            break;
        case 2:
            self->rotation.pitch = -ANGLE_45;
            self->rotation.heading = owner->rotation.heading - ANGLE_90;
            self->rotation.roll = 85;
            self->velocity.y = -160;
            self->velocity.z = -160;
            self->velocity.x = 0;
            self->acceleration.y = 10;
            self->acceleration.z = 10;
            break;
        case 3:
            self->rotation.pitch = ANGLE_45;
            self->rotation.heading = owner->rotation.heading - ANGLE_90;
            self->rotation.roll = 85;
            self->velocity.x = 0;
            self->velocity.y = 160;
            self->velocity.z = -160;
            self->acceleration.y = -10;
            self->acceleration.z = 10;
            break;
    }
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    GanburiLimb_RunStep(self);
}

/* 0x800F30A8 */
void GanburiLimb_ReturnToBody(Model *self)
{
    Actor *body;
    GanburiLimbData *data;
    PartPosition *socketPosition;
    int stepsLeft;
    int delta;
    data = GANBURI_LIMB_DATA(self);
    body = data->body;
    switch (self->phase) {
        case 0:
            switch (self->variant) {
                case 0:
                    *(int16_t *)&self->pitchSpeed = -64;
                    self->turnSpeed = 128;
                    self->acceleration.y = 10;
                    self->acceleration.z = 10;
                    break;
                case 1:
                    self->pitchSpeed = 64;
                    self->turnSpeed = 128;
                    self->acceleration.y = -10;
                    self->acceleration.z = 10;
                    break;
                case 2:
                    *(int16_t *)&self->pitchSpeed = -64;
                    self->turnSpeed = -128;
                    self->acceleration.y = 10;
                    self->acceleration.z = 10;
                    break;
                case 3:
                    self->pitchSpeed = 64;
                    self->turnSpeed = -128;
                    self->acceleration.y = -10;
                    self->acceleration.z = 10;
                    break;
            }
            self->phase++;
            data->strikeTimer = 8;
        case 1:
            self->rotation.heading += self->turnSpeed;
            self->rotation.pitch += self->pitchSpeed;
            if (--data->strikeTimer == 0) {
                self->phase++;
                GANBURI_DATA(body)->limbsReadyToReturn |= (uint8_t)(1 << self->variant);
                data->strikeTimer = 10;
            }
            break;
        case 2:
            if (GANBURI_DATA(body)->limbs != GANBURI_DATA(body)->limbsReadyToReturn) {
                return;
            }
            socketPosition = GetModelPartPosition(body, self->variant + 1);
            stepsLeft = data->strikeTimer;
            delta = socketPosition->x - self->position.components.x.parts.units;
            self->position.components.x.parts.units += delta / stepsLeft;
            delta = socketPosition->y - self->position.components.y.parts.units;
            self->position.components.y.parts.units += delta / stepsLeft;
            delta = socketPosition->z - self->position.components.z.parts.units;
            self->position.components.z.parts.units += delta / stepsLeft;
            if (--data->strikeTimer == 0) {
                GANBURI_DATA(body)->limbsSeen |= (uint8_t)(1 << self->variant);
                ENTITY_START_STATE(self, 3);
            }
            break;
    }
}

/* 0x800F377C */
void GanburiLimb_AnimateEffect(Model *self, GanburiLimbData *data)
{
    EffectPacket *packet;
    EntityPosition position;
    uint32_t brightness;
    switch (data->phaseTimer) {
        case 0:
            return;
        case 1:
            data->phaseTimer++;
            data->glowBrightness = 0;
            break;
        case 2:
            if (++data->glowBrightness == 7) {
                data->phaseTimer++;
            }
            break;
        case 3:
            break;
        case 4:
            if (--data->glowBrightness == 0) {
                data->phaseTimer = 0;
                data->glowBrightness = 0;
            }
            break;
    }
    packet = (EffectPacket *)g_nextEffectPacket;
    position = self->position.coordinates;
    MovePositionAtHeading(&position, self->rotation.heading, 0, 0, -2240);
    brightness = data->glowBrightness;
    packet->c = 0xf0000000;
    packet->mode = brightness * 0x1010f * 2 | 0x22000000;
    packet->xy = (uint16_t)position.x.parts.units | ((uint32_t)position.y.parts.units << 16);
    packet->z = (uint16_t)position.z.parts.units | 0x10000;
    packet->tex = 0x80;
    packet->tag = 0x4000;
    g_nextEffectPacket = (void *)++packet;
}

/* 0x800F260C */
void UpdateGanburiLimb(Model *self)
{
    self->tint = ENTITY_TINT_NORMAL;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_ganburiLimbStates[self->state](self);
    GanburiLimb_AnimateEffect(self, GANBURI_LIMB_DATA(self));
    SetGanburiLimbHitSphere(self);
}

/* 0x800F28EC */
void GanburiLimb_RunStep(Model *self)
{
    unsigned damage;
    GanburiLimbData *data = GANBURI_LIMB_DATA(self);
    g_ganburiLimbSteps[self->step](self);
    damage = data->hit.flags & HIT_DAMAGE;
    if (damage) {
        self->tint = ENTITY_TINT_FLASH;
        if (AddEntityLife(self, -damage))
            ENTITY_START_STATE(self, 2);
    }
}

/* 0x800F3380 */
void SetGanburiLimbHitSphere(Model *limb)
{
    ShortVector center;
    GanburiLimbData *data = GANBURI_LIMB_DATA(limb);
    data->hit.flags = 0;
    data->hit.x = limb->previousPosition.x.parts.units;
    data->hit.z = limb->previousPosition.z.parts.units;
    center.x = limb->position.components.x.parts.units;
    center.y = limb->position.components.y.parts.units;
    center.z = limb->position.components.z.parts.units;
    MoveShortPositionAtHeading(&center.x, (int)limb->rotation.heading, 0, 0, -1600);
    AddHitSphere(&center.x, &data->hit, (uint32_t)limb->index << 24 | 0x400e1b,
                 g_entityVariantStats[limb->type]->contactDamage | HIT_BODY);
}
