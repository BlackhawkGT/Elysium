#include "angles.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_shadows.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "object_functions.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "sera.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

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

/* 0x800FABCC */
void SpinningBladeTrap_SlideBackAndForth(Model *self)
{
    int reached = 0;
    SpinningBladeTrapData *data = SPINNING_BLADE_TRAP_DATA(self);
    EntityBody *child;
    int16_t *maxSpeed = g_spinningBladeTrapSpeeds[self->variant], *target;
    int distance, dx, dz;
    if (self->travelHeadingData.reversed == 0) {
        target = &data->endX;
    } else {
        target = (int16_t *)&data->startX;
    }
    dx = self->position.components.x.parts.units - target[0];
    dz = self->position.components.z.parts.units - target[1];
    distance = SquareRoot0(dx * dx + dz * dz);
    if (!*(signed char *)&self->spawn.settings.spawnSetting4) {
        switch (self->step) {
            case 0:
                self->velocity.z += self->acceleration.z;
                if (self->velocity.z >= *maxSpeed) {
                    self->velocity.z = *maxSpeed;
                    self->step = 1;
                }
                break;
            case 1:
                if (ComputeFixedPointProjectionTerm(-self->velocity.z, self->acceleration.z) >= (distance << 16)) {
                    self->velocity.z -= self->acceleration.z;
                    self->step = 2;
                    PlaySoundAt(SOUND_GRINDING, &self->position.coordinates);
                }
                break;
            case 2:
                self->velocity.z -= self->acceleration.z;
                if (self->velocity.z <= 0 || (distance << 4) < self->velocity.z) {
                    self->position.components.x.parts.units = target[0];
                    self->position.components.z.parts.units = target[1];
                    SpinningBladeTrap_ToggleTargetHeading(self, data);
                    reached = 1;
                    self->step = 0;
                }
                break;
        }
        MovePositionAtHeading(&self->position.coordinates, self->moveHeading, 0, 0, -self->velocity.z);
        if (TestEntityMapCollision(self) < 0) {
            if ((MoveEntityWithMapCollision((struct EntityBody *)self) & COLLISION_WALL) && !reached) {
                StartCameraShakeAt(2560, 512, 256, 2048, &self->position.coordinates);
                SpinningBladeTrap_ToggleTargetHeading(self, data);
                self->step = 0;
            }
        }
        self->rotation.heading -= 128;
        if (self->subPhase) {
            child = GetEntityByHandle(self->subPhase);
            if ((child->flags & 1) && child->type == 0x18) {
                child->position.coordinates = self->position.coordinates;
                COPY_FACING(child->rotation, self->rotation);
            }
        }
    }
}

/* 0x800FAE90 */
void SpinningBladeTrap_ToggleTargetHeading(Model *self, SpinningBladeTrapData *track)
{
    short *target;
    int heading;
    self->velocity.z = 0;
    self->travelHeadingData.reversed ^= 1;
    if (self->travelHeadingData.reversed == 0) {
        target = &track->endX;
    } else {
        target = (short *)&track->startX;
    }
    heading = ratan2(self->position.components.x.parts.units - target[0],
                     self->position.components.z.parts.units - target[1]);
    self->moveHeading = (uint16_t)heading & ANGLE_MASK;
}
