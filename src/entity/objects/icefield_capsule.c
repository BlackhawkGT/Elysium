#include "character_functions.h"
#include "common_unit_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "map_piece.h"
#include "object_functions.h"
#include "player.h"
#include "player_record.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "entity_animation_functions.h"

/* 0x800F2A28 */
void UpdateIcefieldCapsule(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if (self->state == 0) {
        if (AttachEntityModelVariant(self, &self->variant) == 0) {
            RemoveModel(self);
            return;
        }
        *(uint32_t *)&self->velocity = 0;
        *(uint32_t *)&self->velocity.z = 0;
        *(uint32_t *)&self->acceleration = 0;
        *(uint32_t *)&self->acceleration.z = 0;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->flags |= ENTITY_VISIBLE;
        self->previousPosition = self->position.coordinates;
        SAVE_PREVIOUS_FACING(self);
        self->airborne = 0;
        self->onEntity = 0;
        self->groundEntity = 0;
        self->collisionShape = &g_icefieldCapsuleCollisionShape;
        self->entityCollision = 0;
        self->extraCollisionShapes = 0;
        self->extraCollisionShapeCount = 0;
        switch (self->variant) {
            case 0:
                SetSecondaryMotionModeBits(self, 1, 0);
                SetMapPieceState(
                    g_mapCells[g_mapCellCountX *
                                   ((self->position.components.z.parts.units >> 9) - (short)(g_mapCellMinZ - 64)) +
                               ((self->position.components.x.parts.units >> 9) - (short)(g_mapCellMinX - 64))]
                        .attribute,
                    1);
                break;
        }
        self->position.components.y.value = (uint32_t)(GetEntityFloorHeight(self) + 144) << 16;
        FIObjectOnFloor(self, self->position.components.y.parts.units - 0x90); /* frame interpolation */
        ENTITY_START_STATE(self, 1);
        return;
    }
    self->position.components.y.value = (uint32_t)(GetEntityFloorHeight(self) + 144) << 16;
    FIObjectOnFloor(self, self->position.components.y.parts.units - 0x90); /* frame interpolation */
}
