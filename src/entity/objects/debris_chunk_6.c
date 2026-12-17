#include "callbacks_entity.h"
#include "debris_chunk_collision.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "object_functions.h"
#include "player.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "weapon_functions.h"
#include "world_functions.h"
void DebrisChunk_AddHitSphere();


/* 0x800F68D0 */
void DebrisChunk_TumbleAndFall(Model *self)
{
    int mapHit;
    int halfSize;
    uint32_t collision;
    uint32_t bounds;
    EntityRotation angles;
    halfSize = self->scale.x >> 6;
    bounds = (-(uint32_t)halfSize & 0xffff) | ((uint32_t)halfSize << 16);
    g_debrisChunkCollisionShape = g_debrisChunkCollisionShapeY = g_debrisChunkCollisionShapeZ = bounds;
    if ((DEBRIS_CHUNK_DATA(self)->hit.flags & (HIT_FROM_PLAYER | HIT_TOUCH)) != 0) {
        ENTITY_START_STATE(self, 2);
        self->flags &= ~ENTITY_VISIBLE;
        DebrisChunk_SpawnSmokePuff(self);
        return;
    }
    self->rotation.pitch += self->pitchSpeed;
    self->rotation.roll += self->turnSpeed;
    self->velocity.y += self->acceleration.y;
    if (self->velocity.y > 0) {
        self->spawn.settings.spawnSetting |= 2;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    mapHit = TestEntityMapCollision(self);
    if (mapHit < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((collision & COLLISION_FLOOR) != 0) {
            ENTITY_START_STATE(self, 2);
            self->flags &= ~ENTITY_VISIBLE;
            DebrisChunk_SpawnSmokePuff(self);
            return;
        }
        if ((signed char)self->spawn.settings.spawnSetting != 0) {
            ENTITY_START_STATE(self, 2);
            self->flags &= ~ENTITY_VISIBLE;
            DebrisChunk_SpawnSmokePuff(self);
            QueueMapPieceHit(mapHit, self->spawn.settings.spawnSetting2);
            return;
        }
        /* Only the heading is set; the other angles keep whatever was there. */
        angles.heading = self->rotation.heading;
        ReflectAnglesOnCollision(&angles, collision);
        self->rotation.heading = angles.heading;
    }
    if ((self->spawn.settings.spawnSetting & 1) != 0) {
        DebrisChunk_AddHitSphere(self);
    }
    if (++self->moveHeading >= 600) {
        ENTITY_START_STATE(self, 2);
        self->flags &= ~ENTITY_VISIBLE;
        DebrisChunk_SpawnSmokePuff(self);
    }
}
