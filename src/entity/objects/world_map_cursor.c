#include "angles.h"
#include "callbacks_entity.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "indexed_entity_records.h"
#include "main_resource_sound_dispatch.h"
#include "models_misc.h"
#include "player.h"
#include "player_views.h"
#include "save_data.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "world_map_cursor.h"
#include "world_map_cursor_tables.h"
#include "zimmerman_glyde_gun.h"

/* 0x800E9258 */
WorldMapCursorData g_worldMapCursorData = {
    { { -256, 256, -256, 0, -256, 256 } },
    { 3456, 0, 3616, 3936, 3776, 3776, 3936, 3616, 0, 3456, 160,  3616, 320,  3776, 480,  3936,
      640,  0, 480,  160,  320,  320,  160,  480,  0, 640,  3936, 480,  3776, 320,  3616, 160 },
};

/* 0x800E72B4 */
void UpdateWorldMapCursor(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_worldMapCursorVariants[self->variant](self);
}

/* 0x800E7378 */
void WorldMapCursor_UpdateCursor(Model *self)
{
    int variant;
    uint16_t heading;
    uint16_t target;
    short delta;
    EffectModelData *data = EFFECT_MODEL_DATA(self);
    uint8_t *phase;
    WorldMapCursorTilt *tilts;
    short step;
    int result;
    Model *child;
    if (self->state == 0) {
        result = AttachEntityModelVariant(self, &self->variant);
        if (result == 0) {
            RemoveModel(self);
            return;
        }
        heading = self->rotation.heading;
        variant = self->variant;
        self->airborne = 0;
        self->onEntity = 0;
        self->touchedEntity = 0;
        self->collisionShape = &g_worldMapCursorData.collisionShapes[variant];
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->extraCollisionShapes = 0;
        self->extraCollisionShapeCount = 0;
        self->scale.z = 28;
        self->scale.x = 28;
        self->scale.y = 0;
        self->tint = 0;
        self->spawn.values.spawnValue = heading;
        ENTITY_START_STATE(self, 1);
        SetSecondaryMotionModeBits(self, 1, 0);
        if (*(signed char *)&self->spawn.settings.spawnSetting3 == 0) {
            data->extra.rimblemenjiCore.targetX = 0;
            self->subPhase = 0;
        } else {
            data->extra.rimblemenjiCore.targetX = 20;
            self->subPhase = 1;
        }
    }
    target = self->spawn.values.spawnValue;
    delta = (self->rotation.heading - target) & ANGLE_MASK;
    if (delta != 0) {
        if (delta >= ANGLE_180) {
            delta -= ANGLE_360;
        }
        if ((delta < 0 ? -delta : delta) > 384) {
            step = (delta < 0 ? -delta : delta) >> 1;
        } else {
            step = 192;
        }
        if (delta > 0) {
            if (delta < step) {
                self->rotation.heading = target & ANGLE_MASK;
            } else {
                self->rotation.heading -= step;
            }
        } else if (delta < 0) {
            if (delta > -step) {
                self->rotation.heading = target & ANGLE_MASK;
            } else {
                self->rotation.heading += step;
            }
        }
    }
    tilts = (WorldMapCursorTilt *)g_worldMapCursorData.tiltByDirection;
    self->rotation.pitch = tilts[(((uint32_t)self->rotation.heading + 128) >> 8) & 0xf].pitch;
    self->rotation.roll = tilts[(((uint32_t)self->rotation.heading + 128) >> 8) & 0xf].roll;
    phase = &self->subPhase;
    switch (*phase) {
        case 0:
            if (++*(uint16_t *)&data->extra.rimblemenjiCore.targetX == 20) {
                ++*phase;
            }
            break;
        case 1:
            break;
        case 2:
            if (--*(uint16_t *)&data->extra.rimblemenjiCore.targetX == 0) {
                ++*phase;
            }
            break;
    }
    if (self->step == 0) {
        child = CreateStageModel();
        if (child != 0) {
            child->type = 0x33;
            child->subtype = 0;
            child->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
            child->variant = 0;
            child->position.coordinates = self->position.coordinates;
            COPY_FACING(child->rotation, self->rotation);
            child->spawn.settings.spawnSetting = self->index;
            child->spawn.settings.spawnSetting4 = 1;
        }
        self->step++;
    }
}

/* 0x800E7338 */
void WorldMapCursor_UpdateCursorOrFollower(Model *self)
{
    if (*(signed char *)&self->spawn.settings.spawnSetting4 == 0) {
        WorldMapCursor_UpdateCursor(self);
        return;
    }
    WorldMapCursor_FollowCursor(self);
}

/* 0x800E77C4 */
void WorldMapCursor_UpdateLinkedIconOrFollower(Model *self)
{
    if (*(signed char *)&self->spawn.settings.spawnSetting4 == 0) {
        WorldMapCursor_UpdateLinkedIcon(self);
        return;
    }
    WorldMapCursor_FollowLinkedIcon(self);
}

/* 0x800E76AC */
void WorldMapCursor_FollowCursor(Model *self)
{
    Model *owner;
    if (self->state == 0) {
        if (AttachEntityModelVariant(self, &self->variant) == 0) {
            RemoveModel(self);
            return;
        }
        self->airborne = 0;
        self->onEntity = 0;
        self->touchedEntity = 0;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->collisionShape = &g_worldMapCursorData.collisionShapes[self->variant];
        self->velocity.x = 0;
        self->extraCollisionShapes = 0;
        self->extraCollisionShapeCount = 0;
        self->scale.z = 32;
        self->scale.y = 32;
        self->scale.x = 32;
        ENTITY_START_STATE(self, 1);
    }
    owner = GetEntityByHandle(((signed char)self->spawn.settings.spawnSetting));
    self->position.coordinates = owner->position.coordinates;
    *(EntityFacing *)&self->rotation = *(EntityFacing *)&owner->rotation;
    self->position.components.y.parts.units -= (uint16_t)(*(uint16_t *)&EFFECT_MODEL_DATA(owner)->extra.timer) >> 1;
    self->position.components.z.parts.units += EFFECT_MODEL_DATA(owner)->extra.timer;
}
