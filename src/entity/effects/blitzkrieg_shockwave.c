#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effect_functions.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "map_piece.h"
#include "player.h"
#include "player_views.h"
#include "scalar_types.h"
#include "sera_missile_glow_work.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "entity_variant_dispatch.h"
#include <INLINE_C.H>
#include "ps1_libc.h"
#include "entity_allocators.h"

/* 0x800F8B28 */
void BlitzkriegShockwave_Init(Model *self)
{
    self->flags &= ~ENTITY_VISIBLE;
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->tint = 0x4a52;
    ENTITY_START_STATE(self, 1);
    BlitzkriegShockwave_RunVariant(self);
}

/* 0x800F9068 */
void BlitzkriegShockwave_InitShortWave(Model *self)
{
    if (!AttachEntityModelVariant(self, &self->variant)) {
        RemoveModel(self);
        return;
    }
    self->flags &= ~ENTITY_VISIBLE;
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->collisionShape = 0;
    self->entityCollision = 0;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 291;
    *(uint32_t *)&self->scale = 0;
    self->scale.z = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
    BlitzkriegShockwave_PlayShortWave(self);
}

/* 0x800F9108 */
void BlitzkriegShockwave_PlayShortWave(Model *self)
{
    int16_t *data = g_blitzkriegShockwaveData;
    uint16_t timer = ++data[0];
    switch (timer) {
        case 1:
            self->flags |= ENTITY_VISIBLE;
            g_blitzkriegShockwaveData[1] = 47;
            g_blitzkriegShockwaveData[2] = 47;
            break;
        case 12:
            *(uint32_t *)&self->scale = 0x02000200;
            self->scale.z = 512;
            data[1] = 24;
            data[2] = -47;
            break;
        case 23:
            *(uint32_t *)&self->scale = 0x300;
            self->scale.z = 768;
            data[1] = 0;
            data[2] = 0;
            ENTITY_START_STATE(self, 2);
            self->flags &= ~ENTITY_VISIBLE;
            break;
    }
    self->scale.x += g_blitzkriegShockwaveData[1];
    self->scale.z = self->scale.x;
    self->scale.y += g_blitzkriegShockwaveData[2];
    self->rotation.heading += self->turnSpeed;
}

/* 0x800F92B8 */
void BlitzkriegShockwave_PlayLongWave(Model *self)
{
    uint8_t oldFlags;
    int16_t *data = g_blitzkriegShockwaveData;
    uint16_t timer = ++data[0];
    switch (timer) {
        case 1:
            self->flags |= ENTITY_VISIBLE;
            g_blitzkriegShockwaveData[1] = 28;
            g_blitzkriegShockwaveData[2] = 28;
            break;
        case 19:
            *(uint32_t *)&self->scale = 0x2000200;
            self->scale.z = 512;
            data[1] = 171;
            data[2] = 0;
            break;
        case 21:
            data[1] = -7;
            data[2] = -39;
            break;
        case 34:
            data[1] = 0;
            data[2] = 0;
            oldFlags = self->flags;
            ENTITY_START_STATE(self, 2);
            self->flags = oldFlags & ~ENTITY_VISIBLE;
            break;
    }
    self->scale.x += g_blitzkriegShockwaveData[1];
    self->scale.z = self->scale.x;
    self->scale.y += g_blitzkriegShockwaveData[2];
    self->rotation.heading += self->turnSpeed;
}

/* 0x800F8BB4 */
void BlitzkriegShockwave_SpawnThreeWaves(Model *self)
{
    Model *child;
    uint16_t *state = (uint16_t *)g_blitzkriegShockwaveData;
    uint16_t timer = *state;
    *state = timer + 1;
    switch (self->phase) {
        case 0:
            child = CreateStageModel();
            if (child != 0) {
                child->flags = 1;
                child->type = 0x5d;
                child->subtype = 1;
                child->variant = 0;
                child->statsRow = 0;
                child->position = self->position;
            }
            self->phase++;
            break;
        case 1:
            *state = timer + 2;
            if ((uint16_t)(timer + 2) >= 5) {
                child = CreateStageModel();
                if (child != 0) {
                    child->flags = 1;
                    child->type = 0x5d;
                    child->subtype = 2;
                    child->variant = 1;
                    child->statsRow = 0;
                    child->position = self->position;
                }
                self->phase++;
            }
            break;
        case 2:
            *state = timer + 2;
            if ((uint16_t)(timer + 2) >= 30) {
                child = CreateStageModel();
                if (child != 0) {
                    child->flags = 1;
                    child->type = 0x5d;
                    child->subtype = 1;
                    child->variant = 0;
                    child->statsRow = 0;
                    child->position = self->position;
                }
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
    }
}

/* 0x800F8E3C */
void BlitzkriegShockwave_SpawnWavesAndExplosions(Model *self)
{
    Model *child;
    uint16_t *state = (uint16_t *)g_blitzkriegShockwaveData;
    uint16_t timer = *state;
    *state = timer + 1;
    switch (self->phase) {
        case 0:
            child = CreateStageModel();
            if (child != 0) {
                child->flags = 1;
                child->type = 0x5d;
                child->subtype = 1;
                child->variant = 0;
                child->statsRow = 0;
                child->position = self->position;
            }
            self->phase++;
            break;
        case 1:
            *state = timer + 2;
            if ((uint16_t)(timer + 2) < 5) {
                break;
            }
            child = CreateStageModel();
            if (child != 0) {
                child->flags = 1;
                child->type = 0x5d;
                child->subtype = 2;
                child->variant = 1;
                child->statsRow = 0;
                child->position = self->position;
            }
            self->phase++;
            break;
        case 2:
            *state = timer + 2;
            if ((uint16_t)(timer + 2) < 15) {
                break;
            }
            child = CreateStageModel();
            if (child != 0) {
                child->flags = 1;
                child->type = 0x5d;
                child->subtype = 1;
                child->variant = 0;
                child->statsRow = 0;
                child->position = self->position;
            }
            ENTITY_START_STATE(self, 2);
            break;
        case 3:
            *state = timer + 2;
            if ((uint16_t)(timer + 2) < 30) {
                break;
            }
            child = CreateStageModel();
            if (child != 0) {
                child->flags = 1;
                child->type = 0x5d;
                child->subtype = 1;
                child->variant = 0;
                child->statsRow = 0;
                child->position = self->position;
            }
            ENTITY_START_STATE(self, 2);
            break;
    }
    if ((*(uint16_t *)g_blitzkriegShockwaveData & 3) == 0 && (child = CreateCommonModel()) != 0) {
        child->flags = 1;
        child->type = 7;
        child->subtype = 0;
        child->variant = 0;
        child->statsRow = 0;
        child->position.components.x.value = self->position.components.x.value;
        child->position.components.y.value =
            self->position.components.y.value - ((*(uint16_t *)g_blitzkriegShockwaveData & ~3u) << 24);
        child->position.components.z.value = self->position.components.z.value;
        child->spawn.values.spawnValue = 256;
    }
}

/* 0x800F8D28 */
void BlitzkriegShockwave_SpawnTwoWaves(Model *self)
{
    Model *child;
    uint16_t *state = (uint16_t *)g_blitzkriegShockwaveData;
    uint16_t timer = *state;
    *state = timer + 1;
    switch (self->phase) {
        case 0:
            child = CreateStageModel();
            if (child != 0) {
                child->flags = 1;
                child->type = 0x5d;
                child->subtype = 1;
                child->variant = 0;
                child->statsRow = 0;
                child->position = self->position;
            }
            self->phase++;
            break;
        case 1:
            *state = timer + 2;
            if ((uint16_t)(timer + 2) >= 15) {
                child = CreateStageModel();
                if (child != 0) {
                    child->flags = 1;
                    child->type = 0x5d;
                    child->subtype = 1;
                    child->variant = 0;
                    child->statsRow = 0;
                    child->position = self->position;
                }
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
    }
}

/* 0x800F9218 */
void BlitzkriegShockwave_InitLongWave(Model *self)
{
    if (!AttachEntityModelVariant(self, &self->variant)) {
        RemoveModel(self);
        return;
    }
    self->flags &= ~ENTITY_VISIBLE;
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->collisionShape = 0;
    self->entityCollision = 0;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = -291;
    *(uint32_t *)&self->scale = 0;
    self->scale.z = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
    BlitzkriegShockwave_PlayLongWave(self);
}

/* The fourth halfword of the result is never set. */
/* 0x800EDAE0 */
ResidualVector GetOwnerPosition(void *unused, SeraMissileGlowWork *data)
{
    ResidualVector result;
    (void)unused;
    result.x = data->owner->position.components.x.parts.units;
    result.y = data->owner->position.components.y.parts.units;
    result.z = data->owner->position.components.z.parts.units;
    return result;
}

/* The facing copy includes the movement heading next to it. */
/* 0x800F8A90 */
void UpdateBlitzkriegShockwave(Model *self)
{
    self->previousPosition = self->position.coordinates;
    MODEL_DATA(self)->facing.previous = MODEL_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_blitzkriegShockwaveData = (int16_t *)&self->data;
    g_blitzkriegShockwaveStatesByKind[self->subtype][self->state](self);
}

/* 0x800F8B78 */
void BlitzkriegShockwave_RunVariant(Model *self)
{
    ENTITY_HANDLER(self, g_blitzkriegShockwaveVariants, variant)(self);
}

extern SeraMissileGlowFunc g_seraMissileGlowStates[];

/* 0x800ED254 */
void UpdateSeraMissileGlow(Model *self)
{
    g_seraMissileGlowStates[self->state](self, (SeraMissileGlowWork *)&self->rotation);
}
