#include "angles.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "common_unit_work.h"
#include "debris_chunk_collision.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "object_functions.h"
#include "player.h"
#include "player_record.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"

typedef struct {
    ShortVector scale;
    uint16_t tint;
} ScaleWithTint;

/* 0x800F6770 */
void DebrisChunk_Init(Model *self)
{
    ScaleWithTint savedScale;
    uint32_t firstSeed;
    uint32_t secondSeed;
    savedScale = *(ScaleWithTint *)&self->scale;
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveModel(self);
        return;
    }
    *(uint32_t *)&self->scale = *(uint32_t *)&savedScale.scale;
    self->scale.z = savedScale.scale.z;
    self->flags |= ENTITY_VISIBLE;
    firstSeed = NEXT_RANDOM2();
    self->rotation.pitch = firstSeed & ANGLE_MASK;
    self->rotation.roll = (firstSeed >> 12) & ANGLE_MASK;
    secondSeed = NEXT_RANDOM2();
    self->pitchSpeed = (secondSeed & 0x3ff) - 511;
    self->turnSpeed = ((secondSeed >> 10) & 0x3ff) - 511;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->collisionShape = &g_debrisChunkCollisionBounds;
    self->entityCollision = 0;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->moveHeading = 0;
    ENTITY_START_STATE(self, 1);
}
