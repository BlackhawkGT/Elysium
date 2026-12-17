#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "map_piece.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"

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
