#include "frame_counter.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_macros.h"
#include "models_misc.h"
#include "player.h"
#include "rising_glow_tables.h"
#include "game_globals.h"
#include "struct_copies.h"
#include "player_struct.h"
#include "entity_animation_functions.h"

/* 0x800FE93C */
CollisionShape g_risingGlowCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x800F3184 */
void RisingGlow_Init(Model *self)
{
    EffectModelData *data;
    if (!AttachEntityModelVariant(self, &self->variant)) {
        RemoveModel(self);
        return;
    }
    data = EFFECT_MODEL_DATA(self);
    self->flags |= ENTITY_VISIBLE;
    self->life = 0;
    self->maxLife = 0;
    *(uint32_t *)&self->rotation = 0;
    *(uint32_t *)&self->rotation.roll = 0;
    self->collisionShape = &g_risingGlowCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->velocity.z = 0;
    self->velocity.x = 0;
    self->velocity.y = -512;
    self->airborne = 1;
    self->onEntity = 0;
    self->rotation.roll = 0;
    self->rotation.heading = 0;
    self->rotation.pitch = 0;
    ZeroWordRange(data, (uint8_t *)data + 12);
    data->extra.fade.fadeLevel = 0;
    SetSecondaryMotionModeBits(self, 1, 1);
    self->scale.x <<= 1;
    self->scale.y <<= 1;
    self->scale.z <<= 1;
    self->tint = 0;
    self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self) - 40;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F3410 */
void RisingGlow_SinkAndFadeOut(Model *self)
{
    EffectModelData *data = EFFECT_MODEL_DATA(self);
    uint16_t brightness;
    MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, 0);
    self->velocity.y += 16;
    self->rotation.heading += 128;
    brightness = (uint16_t)data->extra.fade.fadeLevel;
    self->tint =
        brightness | ((uint16_t)data->extra.fade.fadeLevel << 5) | ((uint16_t)data->extra.fade.fadeLevel << 10);
    if (--data->extra.fade.fadeLevel == 0) {
        RemoveModel(self);
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AddShadow((EntityBody *)self, 96, 256, 0);
    }
}

/* 0x800F34D0 */
void RisingGlow_WobbleAndFadeOut(Model *self)
{
    EffectModelData *data = EFFECT_MODEL_DATA(self);
    uint16_t brightness;
    self->rotation.heading += 256;
    self->rotation.roll = g_sinTable64[(g_frameCounter & 0x1f) * 2] * 192 >> 12;
    brightness = (uint16_t)data->extra.fade.fadeLevel;
    self->tint =
        brightness | ((uint16_t)data->extra.fade.fadeLevel << 5) | ((uint16_t)data->extra.fade.fadeLevel << 10);
    if (--data->extra.fade.fadeLevel == 0) {
        RemoveModel(self);
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AddShadow((EntityBody *)self, 48, 256, 0);
    }
}

/* 0x800F30F8 */
void UpdateRisingGlow(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->tint = ENTITY_TINT_NORMAL;
    self->wasOnEntity = self->onEntity;
    g_risingGlowStates[self->state](self);
}

/* 0x800F3284 */
void RisingGlow_RiseAndSpin(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int dx;
    EntityBody *owner;
    int dz;
    EffectModelData *data = EFFECT_MODEL_DATA(self);
    Player *player = &g_player;

    if (!self->step) {
        MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, 0);
        self->velocity.y += 64;
        if (self->velocity.y >= 0) {
            self->velocity.y = 0;
            self->step = 1;
        }
    }
    if (data->extra.fade.fadeLevel < 16) {
        data->extra.fade.fadeLevel += 2;
        if (data->extra.fade.fadeLevel > 15) {
            data->extra.fade.fadeLevel = 16;
            SetSecondaryMotionModeBits(self, 0, 0);
        }
    }
    self->tint = data->extra.fade.fadeLevel | (data->extra.fade.fadeLevel << 5) | (data->extra.fade.fadeLevel << 10);
    self->rotation.heading += 128;
    dx = ((player->position.components.x.value >> 16) & ~0x1ff) - ((self->position.components.x.value >> 16) & ~0x1ff);
    dz = ((player->position.components.z.value >> 16) & ~0x1ff) - ((self->position.components.z.value >> 16) & ~0x1ff);
    owner = self->spawn.owner;
    if ((unsigned)(dx + 512) > 1024 || (unsigned)(dz + 512) > 1024 || !(owner->flags & ENTITY_ACTIVE) ||
        owner->type != 0xa) {
        ENTITY_START_STATE(self, 2);
        SetSecondaryMotionModeBits(self, 1, 1);
    }
    AddShadow((EntityBody *)self, 96, 256, 0);
}
