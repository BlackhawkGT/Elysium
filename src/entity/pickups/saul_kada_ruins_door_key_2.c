#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "struct_copies.h"

/* 0x800F0768 */
void SaulKadaRuinsDoorKey_BounceThenSpin(Model *self)
{
    if (self->phase < 2) {
        MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
        self->velocity.y += self->acceleration.y;
        if (self->velocity.y > 0 &&
            (MoveEntityWithMapCollision((struct EntityBody *)self) & (COLLISION_FLOOR | COLLISION_CEILING))) {
            self->velocity.y = -(self->velocity.y / 2);
            ++self->phase;
        }
    } else {
        self->rotation.heading = (self->rotation.heading + 256) & ANGLE_MASK;
    }
}

#define DOOR_KEY_PACKED_SCALE 0x800080

/* 0x800F05B8 */
void SaulKadaRuinsDoorKey_Init(Model *self)
{
    int type;
    EntityStats *stats;
    int life;
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    type = self->type;
    self->flags |= ENTITY_VISIBLE;
    self->airborne = 0;
    *(uint32_t *)&self->scale = DOOR_KEY_PACKED_SCALE;
    *(uint32_t *)&self->scale.z = DOOR_KEY_PACKED_SCALE;
    self->tint = ENTITY_TINT_NORMAL;
    self->onEntity = 0;
    self->collisionShape = &g_saulKadaRuinsDoorKeyCollisionShape;
    self->mapCollision = 0;
    self->entityCollision = 0;
    stats = VariantStatsOf(type);
    life = (uint16_t)stats->life;
    self->velocity.y = -640;
    self->acceleration.y = 128;
    self->velocity.z = -128;
    *(volatile uint32_t *)&self->data = 0;
    self->state++;
    self->step = 0;
    self->maxLife = life;
    self->life = life;
    SaulKadaRuinsDoorKey_WaitForPickup(self);
}

extern void (*g_saulKadaRuinsDoorKeyStates[])(Model *self);

/* 0x800F0534 */
void UpdateSaulKadaRuinsDoorKey(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_saulKadaRuinsDoorKeyStates[self->state](self);
}
