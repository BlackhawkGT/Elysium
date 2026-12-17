#include "drache_ships.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "models_misc.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "reaverbots_small.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_allocators.h"

/* 0x800EF0A8 */
void Inmii_Init(Actor *self)
{
    InmiiData *data = (InmiiData *)&self->data;
    EntityStats *stats;
    int life;
    int modelAttached;
    Unit *unit;
    modelAttached = AttachEntityModelDefault(self);
    if (modelAttached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life;
    self->collisionShape = &g_inmiiCollisionShape;
    self->extraCollisionShapes = g_inmiiExtraCollisionShapes;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    ENTITY_START_STATE(self, 1);
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 6;
        unit->variant = 1;
        unit->spawnFlags |= 6;
        unit->phase = 16;
        unit->subPhase = 0;
        unit->position.x = 0;
        unit->position.y = 0;
        unit->position.z = -70;
        unit->extra.part = 0;
        unit->spawn.owner = (EntityBody *)self;
    }
}

/* 0x80107A84 */
CollisionShape g_inmiiCollisionShape = { -32, 32, -160, 0, -32, 32 };
