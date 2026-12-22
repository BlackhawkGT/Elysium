#include "actor_state_views.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "common_unit_work.h"
#include "drill_bon.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "glyde_missile_carried.h"
#include "glyde_missile_tables.h"
#include "hit_record.h"
#include "models_props.h"
#include "object_functions.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"

/* 0x800F6D6C */
void UpdateGlydeMissile_CalincaTundra(Model *self)
{
    uint32_t thrownDamage;
    LongVector riderSpot;
    PaddedShortVector center;
    EntityStats *stats;
    EntityRotation *rotation;
    Actor *servbot;
    GlydeMissileData *data;
    int hitOptions;
    thrownDamage = (g_entityStats[0x7a]->life << 6) / 3;
    thrownDamage /= 4;
    stats = &g_entityVariantStats[self->type][self->statsRow];
    data = (GlydeMissileData *)&self->data;
    rotation = &self->rotation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_glydeMissileCalincaTundraStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        if (self->spawn.owner != NO_OWNER) {
            servbot = (Actor *)self->spawn.owner;
            riderSpot = RotateVectorYXZ(rotation, 0, 0, 0);
            servbot->position.coordinates.x.value = self->position.coordinates.x.value + riderSpot.x;
            servbot->position.coordinates.y.value = self->position.coordinates.y.value + riderSpot.y;
            servbot->position.coordinates.z.value = self->position.coordinates.z.value + riderSpot.z;
            servbot->rotation.heading = self->rotation.heading;
            servbot->rotation.pitch = rotation->pitch;
            if (servbot->animation == servbot->previousAnimation) {
                StepPrimaryAnimation(servbot);
            }
        }
    } else {
        if (self->spawn.owner != NO_OWNER) {
            RemoveActor(self->spawn.owner);
        }
        servbot = CreateActor();
        if (servbot != 0) {
            servbot->flags = 1;
            servbot->type = 0xb;
            servbot->variant = 1;
            servbot->spawnFlags |= 2;
            servbot->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
            servbot->spawn.settings.spawnSetting = self->index;
            servbot->spawn.values.spawnValue2 = 0x20;
            riderSpot = RotateVectorYXZ(rotation, 0, 0, 0);
            servbot->position.coordinates.x.value = self->position.coordinates.x.value + riderSpot.x;
            servbot->position.coordinates.y.value = self->position.coordinates.y.value + riderSpot.y;
            servbot->position.coordinates.z.value = self->position.coordinates.z.value + riderSpot.z;
            servbot->rotation.heading = self->rotation.heading;
            servbot->rotation.pitch = rotation->pitch;
        }
    }
    if (self->flags & ENTITY_ACTIVE) {
        hitOptions = data->status;
        center.x = self->position.coordinates.x.parts.units;
        center.y = self->position.coordinates.y.parts.units;
        center.z = self->position.coordinates.z.parts.units;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if (!(hitOptions & 2)) {
            if (!(hitOptions & 1)) {
                AddHitSphere(&center.x, &data->hit, (uint32_t)self->index << 24 | 0x400010,
                             stats->contactDamage | (HIT_BODY | HIT_KNOCKDOWN));
            } else {
                AddHitSphere(&center.x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x200010),
                             thrownDamage | HIT_FROM_PLAYER);
            }
        }
        if (ACTOR_STATE_DATA(self)->state.stateAndStep != 2) {
            AddShadow((EntityBody *)self, 32, 256, 0);
        }
    }
}

/* 0x800F70D0 */
void GlydeMissile_CalincaTundra_Init(Model *self)
{
    uint32_t result;
    Actor *actor;
    int life;
    int distance3D;
    EntityPosition target;
    GlydeMissileData *data = (GlydeMissileData *)&self->data;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    life = g_entityVariantStats[self->type][self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    self->rotation.roll = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->collisionShape = &g_glydeMissileCollisionShape;
    self->extraCollisionShapes = g_glydeMissileExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    ZeroWordRange(data, &self->data.words[3]);
    GetGlydeMissileTarget(self, &target);
    distance3D = GetDistance3D(&self->position.coordinates, &target);
    /* The flight time is divided as an unsigned word before narrowing. */
    data->flightTime = (short)(((uint32_t)distance3D << 4) / 768 >> 2);
    data->timer = data->flightTime + 300;
    ENTITY_START_STATE(self, 1);
    self->spawn.owner = NO_OWNER;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = 1;
        actor->type = 0xb;
        actor->variant = 0;
        actor->spawnFlags |= 2;
        actor->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
        actor->spawn.settings.spawnSetting = self->index;
        actor->spawn.values.spawnValue2 = 0x20;
        actor->position.components.x.parts.units = 0;
        actor->position.components.y.parts.units = 0;
        actor->position.components.z.parts.units = 0;
        actor->animation = 0;
        actor->previousAnimation = ANIMATION_NONE;
        self->spawn.owner = (EntityBody *)actor;
    }
    GlydeMissile_CalincaTundra_SpawnChild(self, data);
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

/* 0x800FD954 */
CollisionShape g_glydeMissileCollisionShape = { -16, 16, -16, 16, -16, 16 };

/* 0x800FD960 */
CollisionCylinder g_glydeMissileExtraCollisionShapes[1] = { { 0, 0, 0, 180, -180, 180 } };
