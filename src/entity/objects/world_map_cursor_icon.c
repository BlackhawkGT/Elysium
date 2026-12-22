#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "fixed_point.h"
#include "flutter_fire_model.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "indexed_entity_records.h"
#include "map_piece.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map_cursor_tables.h"

/* 0x800E7804 */
void WorldMapCursor_UpdateLinkedIcon(Model *self)
{
    Model *child;
    WorldMapCursorTilt *tilts;
    if (self->state == 0) {
        if (AttachEntityModelVariant(self, &self->variant) == 0) {
            RemoveModel(self);
            return;
        }
        self->airborne = 0;
        self->onEntity = 0;
        self->touchedEntity = 0;
        self->collisionShape = &g_worldMapCursorData.collisionShapes[self->variant];
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->extraCollisionShapes = 0;
        self->extraCollisionShapeCount = 0;
        self->scale.z = 56;
        self->scale.x = 56;
        self->scale.y = 0;
        self->tint = 0;
        self->spawn.values.spawnValue = self->rotation.heading;
        ENTITY_START_STATE(self, 1);
        SetSecondaryMotionModeBits(self, 1, 0);
    }
    tilts = (WorldMapCursorTilt *)g_worldMapCursorData.tiltByDirection;
    self->rotation.pitch = tilts[((uint32_t)(self->rotation.heading + 128) >> 8) & 0xf].pitch;
    self->rotation.roll = tilts[((uint32_t)(self->rotation.heading + 128) >> 8) & 0xf].roll;
    if (self->step == 0) {
        child = CreateStageModel();
        if (child != 0) {
            child->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
            child->type = 0x33;
            child->subtype = 0;
            child->variant = 1;
            child->position.coordinates = self->position.coordinates;
            COPY_FACING(child->rotation, self->rotation);
            child->spawn.settings.spawnSetting = self->index;
            child->spawn.settings.spawnSetting4 = 1;
        }
        self->step++;
    }
}

/* 0x800E79A0 */
void WorldMapCursor_FollowLinkedIcon(Model *self)
{
    EntityBody *owner;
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
        self->scale.z = 72;
        self->scale.y = 72;
        self->scale.x = 72;
        ENTITY_START_STATE(self, 1);
    }
    owner = GetEntityByHandle(*(signed char *)&self->spawn.settings.spawnSetting);
    self->position.coordinates = owner->position.coordinates;
    COPY_FACING(self->rotation, owner->rotation);
    self->position.components.y.parts.units -= 12;
    self->position.components.z.parts.units += 24;
}
