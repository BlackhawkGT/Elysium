#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocation_views.h"
#include "entity_views.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "townsperson.h"
#include "townsperson_functions.h"
#include "townsperson_yosyonke_a_update.h"
#include "units.h"
#include "world_units.h"

/* 0x800EC45C */
void Townsperson_YosyonkeAVariant2_Init(Actor *self)
{
    TownspersonYosyonkeAData *data = TOWNSPERSON_YOSYONKE_A_DATA(self);
    EntityStats *stats;
    uint32_t life;
    self->flags |= ENTITY_VISIBLE;
    if (!AttachEntityModelVariant(self, &self->variant)) {
        RemoveActor(self);
        return;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    *(uint32_t *)&self->acceleration.x = 0;
    *(uint32_t *)&self->acceleration.z = 0;
    ResetScale(self);
    self->animation = 1;
    self->previousAnimation = 0xff;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    stats = EntityStatsOf(self->type);
    /* Assumes this type has stats. */
    life = stats->life;
    self->maxLife = (uint16_t)life;
    self->life = (uint16_t)(life << 4);
    self->collisionShape = &g_townspersonYosyonkeAVariant2CollisionShape;
    self->extraCollisionShapes = &g_townspersonYosyonkeAVariant2ExtraCollisionShapes;
    self->extraCollisionShapeCount = 1;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.coordinates.x.parts.units;
    data->hit.z = self->position.coordinates.z.parts.units;
    data->hit.flags = 0;
    self->headPitchData.headPitch = 0;
    self->headTurnData.headTurn = 0;
    ((ActorAllocationData *)self)->initialization.stateWord = 1;
    self->position.coordinates.y.parts.units = (short)GetEntityFloorHeight((EntityBody *)self);
}

/* 0x800EC6D0 */
void Townsperson_StandIdleOnce(Actor *actor)
{
    TownspersonYosyonkeAData *data = TOWNSPERSON_YOSYONKE_A_DATA(actor);
    if (!actor->phase) {
        data->behavior = 0;
        actor->animation = 0;
        ENTITY_START_PHASE(actor, 1);
    }
}
