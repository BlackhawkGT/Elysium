#include "ps1_libgte.h"
#include "scene_entity_functions.h"
#include "entity_shadows.h"
#include "struct_copies.h"
#include "entity_views.h"
#include "event_scene.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "object_functions.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_views.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_allocators.h"

/* 0x800FAA30 */
void SpinningBladeTrap_Init(Model *self)
{
    uint8_t *variant;
    SpinningBladeTrapData *data;
    Model *child;
    uint16_t *speeds;
    variant = &self->spawn.settings.spawnSetting4;
    data = SPINNING_BLADE_TRAP_DATA(self);
    ENTITY_START_STATE(self, 1);
    if (AttachEntityModelVariant(self, variant) == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN;
    self->maxLife = 1;
    self->life = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->collisionShape = &g_spinningBladeTrapCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ZeroWordRange(data, &self->data.words[3]);
    data->startX = self->position.components.x.parts.units;
    data->startZ = self->position.components.z.parts.units;
    data->endX = ((signed char)self->spawn.settings.spawnSetting << 9) + self->position.components.x.parts.units;
    data->endZ = ((signed char)self->spawn.settings.spawnSetting2 << 9) + self->position.components.z.parts.units;
    speeds = (uint16_t *)g_spinningBladeTrapSpeeds[self->variant];
    self->moveHeading = ratan2((short)data->startX - data->endX, (short)data->startZ - data->endZ) & ANGLE_MASK;
    self->acceleration.z = speeds[1];
    if (*(signed char *)&self->spawn.settings.spawnSetting4 == 0) {
        child = CreateStageModel();
        if (child != 0) {
            child->flags = 1;
            child->type = 0x18;
            child->subtype = 0;
            child->spawnFlags |= 2;
            child->variant = self->variant;
            child->spawn.settings.spawnSetting4 = 1;
            child->position.coordinates = self->position.coordinates;
            self->subPhase = child->index;
        }
    }
}

/* 0x800FA8D8 */
void UpdateSpinningBladeTrap(Model *self)
{
    ResidualVector bottom, top;
    HitRecord *hits = HIT_RECORD_DATA(self);
    EntityStats *stats;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_spinningBladeTrapStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        stats = g_entityStats[32];
        bottom.x = top.x = self->position.components.x.parts.units;
        bottom.z = top.z = self->position.components.z.parts.units;
        bottom.y = self->position.components.y.parts.units + 256;
        top.y = self->position.components.y.parts.units + 768;
        AddHitCapsule(&bottom.x, 32, &top.x, 32, hits, ((unsigned)self->index << 24) | 0x481000,
                      stats->contactDamage | 0xa80000);
        hits->x = top.x;
        hits->z = top.z;
        AddShadowAt((struct EntityBody *)self, &top.x, 96, 256, 0);
    }
}
