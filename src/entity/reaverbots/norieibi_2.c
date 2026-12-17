#include "common_unit_work.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "geetz_wingtip_trail_work.h"
#include "norieibi.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "norieibi_state1.h"
#include "entity_views.h"
#include "actor_animation_status.h"
#include "math_macros.h"
#include "angles.h"
#include "player_struct.h"
#include "sound_names.h"

/* 0x800F06DC */
void Norieibi_Variant1_OutOfWater(Actor *self)
{
    int damageResult;
    self->tint = ENTITY_TINT_NORMAL;
    if ((NORIEIBI_VARIANT_1_DATA(self)->status & NORIEIBI_IGNORES_HITS) == 0) {
        damageResult = Norieibi_Variant1_TakeDamage(self);
        if (damageResult < 0) {
            Norieibi_Variant1_ExplodeAndDropPickups(self);
            return;
        }
    }
    g_norieibiVariant1OutOfWaterSteps[self->step](self);
    Norieibi_Variant1_MoveWithCollision(self);
}

/* 0x800EE608 */
void Norieibi_Init(Actor *self)
{
    uint32_t result;
    int life;
    NorieibiData *data = NORIEIBI_DATA(self);
    result = AttachEntityModelVariant(self, 0);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = 0;
    life = (uint16_t)g_entityStats[self->type][self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_norieibiCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->homeY = self->position.components.y.parts.units;
    data->animationFrame = 0;
    if ((signed char)g_playerUnderwater == 1) {
        ENTITY_START_STATE(self, 1);
    } else {
        ENTITY_START_STATE(self, 2);
    }
    MarkEntityCell((uint32_t)self->index, 0);
    ResetScale(self);
}

/* 0x800EF568 */
void Norieibi_OutOfWater(Actor *self)
{
    int damageResult;
    self->tint = ENTITY_TINT_NORMAL;
    damageResult = Norieibi_TakeDamage(self);
    if (damageResult < 0) {
        Norieibi_ExplodeAndDropPickups(self);
        return;
    }
    g_norieibiOutOfWaterSteps[self->step](self);
    Norieibi_MoveWithCollision(self);
}

/* 0x800F0058 */
void Norieibi_Variant1_SwimAround(Actor *self)
{
    uint32_t value;
    NorieibiVariant1Data *data = NORIEIBI_VARIANT_1_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        self->phase = 1;
        self->animation = 0;
        data->animationFrame = 0;
        self->velocity.z = -128;
        *(uint32_t *)&self->velocity = 0;
        data->extra.timer = 16;
    }
    data->extra.timer--;
    if (data->extra.timer == 0) {
        NEXT_RANDOM2();
        value = g_randomSeed & 0xff;
        data->extra.timer = value + 16;
        if ((value & 1) != 0) {
            self->rotation.heading += 4;
        } else {
            self->rotation.heading -= 4;
        }
    }
    value = FindEntityInNearbyCells((EntityBody *)self, &data->nearbyLink, 0);
    if (value != 0) {
        self->rotation.heading += 16;
    }
    if ((data->hit.flags & HIT_TOUCH) != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
}

CollisionShape g_norieibiCollisionShape = { -96, 96, -64, 64, -96, 96 };

/* 0x800EFF64 */
void Norieibi_Variant1_Swim(Actor *self)
{
    int damageResult;
    NorieibiVariant1Data *data = NORIEIBI_VARIANT_1_DATA(self);

    self->tint = ENTITY_TINT_NORMAL;
    if ((data->status & NORIEIBI_IGNORES_HITS) == 0) {
        damageResult = Norieibi_Variant1_TakeDamage(self);
        if (damageResult > 0) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        } else if (damageResult < 0) {
            Norieibi_Variant1_ExplodeAndDropPickups(self);
            return;
        }
    }
    g_norieibiVariant1SwimSteps[self->step](self);
    Norieibi_Variant1_MoveWithCollision(self);
    if (((data->wallHits & (NORIEIBI_CONTACT_WALL_X | NORIEIBI_CONTACT_WALL_Z)) != 0) &&
        ((data->status & NORIEIBI_IGNORES_WALLS) == 0)) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0260 */
void Norieibi_Variant1_DashAtPlayer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int result;
    NorieibiVariant1Data *data;
    short value;
    short headingToPlayer;
    int rise;
    data = NORIEIBI_VARIANT_1_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 4;
            self->animation = 0;
            data->animationFrame = 0;
            ACTOR_DATA(self)->velocity.xy = 0;
            self->spawn.settings.spawnSetting2 = 0;
            self->phase = 1;
            PlaySoundAt(SOUND_SMALL_NORIEIBI_DASH, &self->position.coordinates);
        case 1:
            break;
        default:
            return;
    }
    switch (self->subPhase) {
        case 0:
            self->animation = 4;
            data->extra.timer = 48;
            self->velocity.z = -768;
            data->status |= NORIEIBI_ATTACKING;
            result =
                GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) / (self->velocity.z >> 4);
            if (result != 0) {
                rise = (self->position.components.y.parts.units - g_player.position.components.y.parts.units + 128) /
                       result;
                self->velocity.y = rise << 4;
                value = rise << 4;
                if (ABS(value) > 128) {
                    if (self->velocity.y > 0)
                        self->velocity.y = 128;
                    else
                        self->velocity.y = -128;
                }
            } else {
                self->velocity.y = 0;
            }
            self->subPhase++;
        case 1:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->animation = 5;
                self->subPhase++;
            }
        case 2:
            headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            self->headPitchData.targetHeading = headingToPlayer;
            if (TurnEntityToward(self, headingToPlayer, 256) == 0 || (data->hit.flags & HIT_TOUCH) != 0 ||
                (data->wallHits & (NORIEIBI_CONTACT_WALL_X | NORIEIBI_CONTACT_WALL_Z)) != 0) {
                self->animation = 5;
                self->subPhase = 3;
            }
            MoveEntityLocal(self, 0, self->velocity.y, self->velocity.z);
            break;
        case 3:
            if (--data->extra.timer == 0 ||
                (data->wallHits & (NORIEIBI_CONTACT_WALL_X | NORIEIBI_CONTACT_WALL_Z)) != 0) {
                if ((self->velocity.y >> 7) != 0)
                    self->velocity.y = -(self->velocity.y >> 2);
                else
                    self->velocity.y = -self->velocity.y;
                self->animation = 6;
                data->status &= ~NORIEIBI_ATTACKING;
                self->velocity.z = -128;
                self->subPhase++;
            }
            MoveEntityLocal(self, 0, self->velocity.y, self->velocity.z);
            break;
        case 4:
            MoveEntityLocal(self, 0, self->velocity.y, self->velocity.z);
            if (self->animationStatus != 0) {
                self->animation = 0;
            }
            result = 0;
            if (self->velocity.y > 0) {
                result = self->position.components.y.parts.units >= data->homeY;
            } else if (self->position.components.y.parts.units <= data->homeY) {
                result = 1;
            }
            if (result != 0) {
                self->position.components.y.parts.units = data->homeY;
                self->rotation.pitch = 0;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}
