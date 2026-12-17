#include "angles.h"
#include "boss_functions.h"
#include "common_unit_work.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "glyde_missile_nino_roof_states.h"
#include "geetz_wingtip_trail_work.h"
#include "models_props.h"
#include "player.h"
#include "player_record.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "glyde_missile_carried.h"
#include "glyde_missile_homing.h"
#include "entity_allocators.h"

/* 0x800F5034 */
void UpdateGlydeMissile_NinoRoof(Model *self)
{
    GlydeMissileData *data;
    EntityStats *stats;
    PaddedShortVector center;
    int hitOptions;
    data = (GlydeMissileData *)&self->data;
    stats = g_entityVariantStats[self->type];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_glydeMissileNinoRoofStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        hitOptions = data->status;
        center.x = self->position.components.x.parts.units;
        center.y = self->position.components.y.parts.units;
        center.z = self->position.components.z.parts.units;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((hitOptions & 2) == 0) {
            if ((hitOptions & 1) == 0) {
                AddHitSphere(&center.x, &data->hit, (uint32_t)self->index << 24 | 0x400010,
                             stats->contactDamage | (HIT_BODY | HIT_KNOCKDOWN));
            } else {
                AddHitSphere(&center.x, &data->hit, (uint32_t)self->index << 24 | 0x280010,
                             stats->shotDamage | HIT_FROM_PLAYER);
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            AddShadow((struct EntityBody *)self, 32, 256, 0);
        }
    }
}

/* 0x800F51C4 */
void GlydeMissile_NinoRoof_Init(Model *self)
{
    GlydeMissileData *data = (GlydeMissileData *)&self->data;
    EntityStats *stats;
    int life;
    int attached;
    Unit *trail;
    int distance;
    EntityPosition target;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    stats = VariantStatsOf(self->type);
    life = stats->life;
    *(uint32_t *)&self->velocity = 0;
    self->rotation.roll = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->collisionShape = &g_glydeMissileNinoRoofCollisionShape;
    self->extraCollisionShapes = g_glydeMissileNinoRoofExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[3]);
    GetGlydeMissileStage18Target(self, &target);
    distance = GetDistance3D(&self->position.coordinates, &target);
    data->timer = (data->flightTime = (short)((uint32_t)(distance << 4) / 768 >> 2)) + 300;
    ENTITY_START_STATE(self, 1);
    trail = CreateStageUnit();
    if (trail != 0) {
        trail->flags = 1;
        trail->type = 0x10;
        trail->variant = 1;
        trail->spawnFlags |= 6;
        trail->spawn.settings.spawnSetting = self->index;
        trail->spawn.values.spawnValue2 = 0x20;
        trail->position.x = 0;
        trail->position.y = 0;
        trail->position.z = 128;
    }
    GlydeMissile_NinoRoof_SpawnChild(self, data);
}

/* 0x800F7594 */
void GlydeMissile_CalincaTundra_Carried(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int release;
    Player *player = &g_player;
    GlydeMissileData *data = (GlydeMissileData *)&self->data;
    if (self->phase == 0) {
        data->status = 2;
        data->target = 0;
        self->rotation.pitch = 0;
        ENTITY_START_PHASE(self, 1);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, -16, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            data->status = release;
            if (player->lockOnTarget != 0) {
                data->target = player->lockOnTarget[2];
            }
            self->pitchSpeed = 64;
            self->turnSpeed = 64;
            self->rotation.pitch = player->rotation.pitch;
        } else {
            data->status = 0;
            self->rotation.pitch = -ANGLE_90;
        }
        self->rotation.heading = player->rotation.heading;
        self->airborne = 1;
        data->flightTime = 300;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        GlydeMissile_CalincaTundra_SpawnChild(self, data);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        GlydeMissile_CalincaTundra_HomeOnTarget(self);
    }
}

/* 0x800F5650 */
void GlydeMissile_NinoRoof_Carried(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int release;
    Player *player = &g_player;
    GlydeMissileData *data = (GlydeMissileData *)&self->data;
    if (self->phase == 0) {
        data->status = 2;
        data->target = 0;
        self->rotation.pitch = 0;
        ENTITY_START_PHASE(self, 1);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, -16, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            data->status = release;
            if (player->lockOnTarget != 0) {
                data->target = player->lockOnTarget[2];
            }
            self->pitchSpeed = 64;
            self->turnSpeed = 64;
            self->rotation.pitch = player->rotation.pitch;
        } else {
            data->status = 0;
            self->rotation.pitch = -ANGLE_90;
        }
        self->rotation.heading = player->rotation.heading;
        self->airborne = 1;
        data->flightTime = 60;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        GlydeMissile_NinoRoof_SpawnChild(self, data);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        GlydeMissile_NinoRoof_HomeOnTarget(self);
    }
}

/* 0x801079BC */
CollisionShape g_glydeMissileNinoRoofCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x801079C8 */
CollisionCylinder g_glydeMissileNinoRoofExtraCollisionShapes[1] = { { 0, 0, 0, 180, -180, 180 } };

/* 0x801079D4 */
ModelFunc g_glydeMissileNinoRoofStates[4] = {
    GlydeMissile_NinoRoof_Init,
    GlydeMissile_NinoRoof_FlyAtTarget,
    GlydeMissile_NinoRoof_CarriedThenThrown,
    GlydeMissile_NinoRoof_Explode,
};
