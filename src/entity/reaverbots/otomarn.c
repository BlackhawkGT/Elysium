#include "callbacks.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "common_model_functions.h"
#include "common_model_work_views.h"
#include "drache_ships.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_dispatch.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "explosion_particles.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "map_piece.h"
#include "map_sweep_runtime.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_props.h"
#include "otomarn_states.h"
#include "pickup_states.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "rotating_ice_blade_functions.h"
#include "save_summary.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include <INLINE_C.H>

/* 0x80104060 */
void Otomarn_Init(Model *self)
{
    OtomarnMotionData *data;
    EntityStats *stats;
    short life;
    int attached;
    attached = AttachEntityModelVariant(self, &self->statsRow);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    stats = g_entityVariantStats[self->type];
    data = (OtomarnMotionData *)&self->data;
    ZeroWordRange(&self->velocity, &self->entityCollision);
    ZeroWordRange(&data->heading, &self->data.words[3]);
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    life = (uint16_t)stats->life << 4;
    self->maxLife = life;
    self->life = life;
    self->spawn.settings.spawnSetting4 = 0;
    self->spawn.settings.spawnSetting3 = self->variant * 16 + 64;
    data->heading = self->rotation.heading;
    data->turnHeading = 0;
    ENTITY_RESET_PHASE(self);
    self->collisionShape = &g_otomarnCollisionShape;
    self->extraCollisionShapes = g_otomarnExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        self->state = 2;
        self->velocity.z = g_otomarnSpeeds[self->variant];
        self->spawn.values.spawnValue = (uint16_t)self->variant * 16 + 60;
        return;
    }
    self->state = 1;
    self->velocity.z = 0;
    self->scale.y = 0;
    self->spawn.values.spawnValue = 60;
}

/* 0x80104CDC */
void Otomarn_FlyWhenThrown(Model *self)
{
    ShortVector position;
    HitRecord *hits;
    OtomarnData *data = OTOMARN_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    if (TestEntityMapCollision(self) < 0) {
        data->spawner->spawn.settings.spawnSetting &= ~(1u << (self->variant + 4));
        self->state = 4;
        return;
    }
    if ((data->hit.flags & (HIT_BODY | HIT_ARMOR)) != 0) {
        data->spawner->spawn.settings.spawnSetting &= ~(1u << (self->variant + 4));
        self->state = 4;
        return;
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    hits = &data->hit;
    AddHitSphere(&position.x, hits, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x200010),
                 (HIT_KNOCKDOWN | HIT_FROM_PLAYER | 0x40));
}

/* 0x80104A20 */
void Otomarn_FlipOverStunned(Model *self)
{
    OtomarnData *data = OTOMARN_DATA(self);
    if (self->velocity.z < 0) {
        self->acceleration.z = 16;
    } else {
        self->acceleration.z = 0;
        self->velocity.z = 0;
    }
    switch ((uint8_t)self->phase) {
        case 0:
            self->rotation.roll += 96;
            switch (self->rotation.roll) {
                case 1536:
                    self->spawn.values.spawnValue = 240;
                    self->phase++;
                    break;
            }
            break;
        case 1:
            self->spawn.values.spawnValue--;
            if (self->spawn.values.spawnValue == 0) {
                self->phase++;
                return;
            }
            break;
        case 2:
            self->rotation.roll -= 96;
            if (self->rotation.roll == 0) {
                data->turnHeading = 0;
                self->spawn.values.spawnValue = (((uint16_t)NEXT_RANDOM2() & 1) + 1) * 60;
                self->velocity.z = g_otomarnSpeeds[self->variant];
                self->acceleration.z = 0;
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x80103FFC */
void UpdateOtomarn(Model *self)
{
    g_otomarnStates[self->state](self);
    if (self->state != 3 || self->step != 0)
        AddShadow((struct EntityBody *)self, 64, 256, 0);
}

/* 0x80105038 */
void Otomarn_ExplodeAndDropPickups(Model *self)
{
    EntityStats *stats = g_entityVariantStats[self->type];
    Model *explosion = CreateCommonModel();
    if (explosion) {
        explosion->flags = 1;
        explosion->type = 7;
        explosion->variant = 0;
        explosion->spawnFlags |= 2;
        explosion->position.components.x.value = self->position.components.x.value;
        explosion->position.components.y.value = self->position.components.y.value;
        explosion->position.components.z.value = self->position.components.z.value;
        explosion->spawn.values.spawnValue = 0x80;
        explosion->spawn.values.spawnValue2 = 0;
    }
    DropPickups(&self->position.coordinates, stats->dropTable);
    RemoveModel(self);
}

CollisionShape g_otomarnCollisionShape = { -64, 64, -32, 32, -64, 64 };

extern ModelFunc g_otomarnCarriedSteps[];

/* 0x80104B70 */
void Otomarn_RunCarriedSteps(Model *self)
{
    ENTITY_HANDLER(self, g_otomarnCarriedSteps, step)(self);
}

/* 0x80104190 */
void Otomarn_Emerge(Model *self)
{
    if (--self->spawn.values.spawnValue == 0) {
        self->state = 2;
        self->velocity.z = g_otomarnSpeeds[self->variant];
        self->spawn.values.spawnValue = (uint16_t)self->variant * 16 + 60;
        return;
    }
    self->scale.y = (60 - self->spawn.values.spawnValue) * 512 / 60;
    self->position.components.y.parts.units =
        64 - (self->variant + 1) * ((60 - self->spawn.values.spawnValue) << 5) / 60;
}

/* 0x80104E1C */
void Otomarn_FallAfterDrop(Model *self)
{
    OtomarnData *data = (OtomarnData *)&self->data;
    HeadingVector pos;
    uint32_t collision;
    HitRecord *hits;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    if (self->position.components.y.parts.units < 32 - self->variant * 32) {
        if (TestEntityMapCollision(self) < 0) {
            collision = MoveEntityWithMapCollision((struct EntityBody *)self);
            if ((collision & COLLISION_WALL) != 0) {
                pos.angles.pitch = 0;
                pos.angles.heading = data->heading;
                pos.angles.roll = 0;
                ReflectAnglesOnCollision(&pos.angles, collision);
                data->heading = pos.angles.heading;
            }
            if ((collision & COLLISION_FLOOR) != 0) {
                data->spawner->spawn.settings.spawnSetting &= ~(1 << (self->variant + 4));
                self->state = 4;
                return;
            }
        }
        if ((data->hit.flags & HIT_ARMOR) != 0) {
            data->spawner->spawn.settings.spawnSetting &= ~(1 << (self->variant + 4));
            self->state = 4;
            return;
        }
    } else {
        self->position.components.y.parts.units = 32 - self->variant * 32;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = g_otomarnSpeeds[self->variant];
        self->acceleration.y = 0;
        self->spawn.settings.spawnSetting3 = self->variant * 16 + 64;
        self->spawn.settings.spawnSetting4 = 0;
        data->heading = self->rotation.heading;
        data->turnHeading = 0;
        self->state = 2;
        self->step = 0;
        self->spawn.values.spawnValue = self->variant * 16 + 60;
    }
    (hits = &data->hit)->flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    pos.point.x = self->position.components.x.parts.units;
    pos.point.y = self->position.components.y.parts.units;
    pos.point.z = self->position.components.z.parts.units;
    AddHitSphere(&pos.point.x, hits, (uint32_t)self->index << 24 | 0x280010, 0x40);
}

/* 0x80104BAC */
void Otomarn_WiggleWhileCarried(Model *self)
{
    uint32_t release;
    signed char wobbleTimer;
    LongVector throwDirection;
    wobbleTimer = --self->spawn.settings.spawnSetting3;
    if (wobbleTimer < 8) {
        self->rotation.pitch = g_sinTable64[wobbleTimer * 8] >> 5;
    }
    if ((signed char)self->spawn.settings.spawnSetting3 == 0) {
        self->spawn.settings.spawnSetting3 = 24;
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, -16, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&throwDirection, 0, -256, -1024);
            self->velocity.x = 0;
            self->velocity.y = throwDirection.y;
            self->velocity.z = throwDirection.z;
            self->acceleration.y = 64;
            self->rotation.pitch = 0;
            SetEntityPrevPositionToPlayer((struct EntityBody *)self);
            self->step = (uint8_t)release;
            Otomarn_FlyWhenThrown(self);
            return;
        }
        self->velocity.y = -512;
        self->velocity.z = -256;
        self->acceleration.y = 64;
        self->rotation.pitch = 0;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 2;
        Otomarn_FallAfterDrop(self);
    }
}
