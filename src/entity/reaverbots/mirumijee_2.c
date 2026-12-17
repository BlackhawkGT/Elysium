#include "ps1_libc.h"
#include "entity_stats.h"
#include "mirumijee_carrying.h"
#include "entity_views.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "geetz_wingtip_trail_work.h"
#include "mirumijee_matrix_battery.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "entity_allocators.h"
void Mirumijee_FallAfterThrow();


/* 0x800F5928 */
void Mirumijee_Init(Actor *self)
{
    uint32_t result;
    int life;
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    result = AttachEntityModelVariant(self, &self->statsRow);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    life = g_entityStats[self->type][self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_mirumijeeCollisionShape;
    self->extraCollisionShapes = g_mirumijeeExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->hitsLeft = 2;
    ENTITY_START_STATE(self, 1);
    MarkEntityCell((uint32_t)self->index, 0);
}

/* 0x800F69BC */
void Mirumijee_Carried(Actor *self)
{
    int release;
    LongVector throwVelocity;
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    if (self->phase == 0) {
        data->status = 0x41;
        self->phase = 1;
        self->animation = 15;
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->status &= ~MIRUMIJEE_LIFTED;
        self->engineFlags &= ~ENGINE_ALWAYS_IN_VIEW;
        data->turnSpeed = g_playerRotY;
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity, 0, -512, -896);
            self->velocity.x = 0;
            self->velocity.y = (short)throwVelocity.y;
            self->velocity.z = (short)throwVelocity.z;
            self->animation = 16;
            data->fallHeading = data->turnSpeed;
            release = g_mirumijeeThrowTurns[rand() & 3];
            data->turnSpeed += release;
            data->status |= MIRUMIJEE_THROWN;
        } else {
            self->velocity.y = -480;
            self->velocity.z = -64;
        }
        self->acceleration.y = 64;
        self->rotation.heading = data->turnSpeed;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Mirumijee_FallAfterThrow(self);
    }
}

/* 0x800F6D1C */
void Mirumijee_Explode(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    short timer;
    EntityStats *stats;
    Model *explosion;
    self->tint = ENTITY_TINT_FLASH;
    if (self->step == 0) {
        self->step = 1;
        data->extra.timer = 20;
        if ((signed char)self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        } else {
            data->extra.timer = 8;
        }
        self->acceleration.y = 64;
        self->animation = 0;
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units - 96;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 0x30;
            explosion->spawn.values.spawnValue2 = data->extra.timer;
        }
    }
    if ((data->extra.timer & 1) != 0) {
        self->tint = 0x4214;
    }
    timer = data->extra.timer - 1;
    data->extra.timer = timer;
    if (timer == 0) {
        stats = g_entityStats[self->type];
        stats += self->statsRow;
        DropPickups(&self->position.coordinates, stats->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal((struct EntityBody *)self, (int)self->velocity.x, (int)self->velocity.y, (int)self->velocity.z);
    if ((signed char)self->airborne != 0) {
        self->velocity.y += self->acceleration.y;
    }
    Mirumijee_MoveWithCollision(self);
    if (((signed char)self->wasAirborne != 0) && ((signed char)self->airborne == 0)) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}
