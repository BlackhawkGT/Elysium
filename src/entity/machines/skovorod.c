#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "skovorod.h"
#include "game_globals.h"
#include "player.h"
#include "angles.h"
#include "random.h"
#include "world_units.h"
#include "models_misc.h"
#include "machine_functions.h"
#include "map_piece.h"
#include "entity_allocators.h"
#include "flag_names.h"
#include "main_resource_bits.h"

/* 0x80052760 */
unsigned Skovorod_SpawnDamagedShipSmoke(Model *self, int16_t *spot)
{
    Model *smoke = CreateStageModel();
    if (smoke) {
        smoke->flags = 1;
        smoke->type = 0x26;
        smoke->spawnFlags |= 2;
        smoke->subtype = 0;
        smoke->variant = 0;
        smoke->spawn.settings.spawnSetting = self->index;
        smoke->spawn.settings.spawnSetting2 = 0;
        smoke->spawn.settings.spawnSetting3 = 30;
        smoke->position.components.x.parts.units = 0;
        smoke->position.components.y.parts.units = spot[2];
        smoke->position.components.z.parts.units = spot[0];
        smoke->rotation.heading = spot[1];
        return smoke->index;
    }
    return 0;
}

/* 0x80051EB4 */
void Skovorod_Init(Model *self)
{
    EntityStats *stats;
    int life;
    if (!AttachEntityModelDefault(self)) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    stats = VariantStatsOf(self->type);
    life = stats->life << 3;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->acceleration.y = -2;
    self->collisionShape = &g_skovorodCollisionShape;
    self->extraCollisionShapes = g_skovorodExtraCollisionShapes;
    self->extraCollisionShapeCount = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
    ClearStageFlag(STAGE_FLAG_NINO_SHIP_DOCK_SKOVOROD_WRECK_GONE);
}

/* 0x800521CC */
void Skovorod_RockAfterHit(Model *self)
{
    short amplitude;
    int limit;
    uint32_t oldAngle;
    if (self->phase == 0) {
        self->pitchAcceleration = ANGLE_45;
        self->acceleration.x = 512;
        ENTITY_START_PHASE(self, 1);
    }
    oldAngle = self->rotation.roll & ANGLE_MASK;
    limit = (short)self->pitchAcceleration;
    self->rotation.roll += self->acceleration.x >> 4;
    if (oldAngle < ANGLE_180) {
        self->acceleration.x -= 256;
    }
    if (oldAngle > ANGLE_180) {
        self->acceleration.x += 256;
    }
    if (self->acceleration.x > limit) {
        self->acceleration.x = limit;
    }
    if (self->acceleration.x < -limit) {
        self->acceleration.x = -limit;
    }
    if ((short)((self->rotation.roll ^ self->previousRotation.roll) & 0x800) != 0) {
        amplitude = self->pitchAcceleration;
        amplitude -= amplitude >> 2;
        self->pitchAcceleration = amplitude;
        if ((uint16_t)(amplitude + 64) < 128) {
            self->step = 0;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x80051B70 */
void UpdateSkovorod(Model *self)
{
    SkovorodData *data;
    ResidualVector capsuleStart;
    ResidualVector capsuleEnd;
    data = SKOVOROD_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    g_skovorodStates[self->state](self);
    self->wasOnEntity = self->onEntity;
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        capsuleStart = MakeHeadingVectorXZ(self->rotation.heading, 640);
        capsuleStart.x += self->position.components.x.parts.units;
        capsuleStart.y += self->position.components.y.parts.units;
        capsuleStart.z += self->position.components.z.parts.units;
        capsuleEnd = MakeHeadingVectorXZ(self->rotation.heading, -640);
        capsuleEnd.x += self->position.components.x.parts.units;
        capsuleEnd.y += self->position.components.y.parts.units - 64;
        capsuleEnd.z += self->position.components.z.parts.units;
        AddHitCapsule(&capsuleStart.x, 35, &capsuleEnd.x, 16, &data->hit,
                      (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x403000), HIT_NO_DANGER_WARNING | HIT_BODY);
        capsuleStart = MakeHeadingVectorXZ((short)(self->rotation.heading + 256), 512);
        capsuleStart.x += self->position.components.x.parts.units;
        capsuleStart.y += self->position.components.y.parts.units;
        capsuleStart.z += self->position.components.z.parts.units;
        capsuleEnd = MakeHeadingVectorXZ((short)(self->rotation.heading + 896), 128);
        capsuleEnd.x += self->position.components.x.parts.units;
        capsuleEnd.y += self->position.components.y.parts.units;
        capsuleEnd.z += self->position.components.z.parts.units;
        AddHitCapsule(&capsuleStart.x, 35, &capsuleEnd.x, 32, &data->hit,
                      (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000), HIT_NO_DANGER_WARNING | HIT_BODY);
        capsuleStart = MakeHeadingVectorXZ((short)(self->rotation.heading - 256), 512);
        capsuleStart.x += self->position.components.x.parts.units;
        capsuleStart.y += self->position.components.y.parts.units;
        capsuleStart.z += self->position.components.z.parts.units;
        capsuleEnd = MakeHeadingVectorXZ((short)(self->rotation.heading - 896), 128);
        capsuleEnd.x += self->position.components.x.parts.units;
        capsuleEnd.y += self->position.components.y.parts.units;
        capsuleEnd.z += self->position.components.z.parts.units;
        AddHitCapsule(&capsuleStart.x, 35, &capsuleEnd.x, 32, &data->hit,
                      (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000), HIT_NO_DANGER_WARNING | HIT_BODY);
        QueueCollisionProbe(self, 1, -1, 0);
    }
}

/* 0x800714B8 */
CollisionShape g_skovorodCollisionShape = { -32, 32, -32, 0, -32, 32 };

/* 0x800522CC */
void Skovorod_SinkAndExplode(Model *self)
{
    SkovorodData *data;
    Model *spawnedModel;
    SmallEntity *spawnedSmallEntity;
    unsigned int i;
    int handle;
    EntityPosition blast;
    data = SKOVOROD_DATA(self);
    switch (self->step) {
        case 0:
            SetMapPieceState(g_mapCells[60 - g_mapCellMinX + g_mapCellCountX * (62 - g_mapCellMinZ)].attribute, 1);
            SetMapPieceState(g_mapCells[62 - g_mapCellMinX + g_mapCellCountX * (62 - g_mapCellMinZ)].attribute, 1);
            self->velocity.y = 0;
            self->pitchSpeed = 0;
            self->rotation.roll = 0;
            self->step = 1;
            for (i = 4; i-- > 0;) {
                handle = data->spawnedModels[i];
                if (handle == 0) {
                    continue;
                }
                spawnedModel = &g_models[handle - MODEL_FIRST_INDEX];
                if (!(spawnedModel->flags & ENTITY_ACTIVE)) {
                    continue;
                }
                spawnedModel->spawn.settings.spawnSetting2 = 1;
            }
            spawnedSmallEntity = CreateSmallEntity();
            if (spawnedSmallEntity != 0) {
                spawnedSmallEntity->flags = 1;
                spawnedSmallEntity->type = 0x1b;
                spawnedSmallEntity->variant = 0;
                spawnedSmallEntity->spawn.values.spawnValue = 0x23;
                spawnedSmallEntity->spawn.settings.spawnSetting3 = 0x7f;
                spawnedSmallEntity->extra.gameFlag = -1;
            }
            SetStageFlag(STAGE_FLAG_NINO_SHIP_DOCK_SKOVOROD_DESTROYED);
            data->timer = 90;
        case 1:
            if ((data->timer & 3) == 0) {
                NEXT_RANDOM2();
                blast.x.value =
                    self->position.components.x.value + (g_skovorodExplosionSpread[g_randomSeed & 0xf] << 16);
                blast.y.value = self->position.components.y.value - WORLD_UNITS(100);
                NEXT_RANDOM2();
                blast.z.value =
                    self->position.components.z.value + (g_skovorodExplosionSpread[g_randomSeed & 0xf] << 16);
                spawnedModel = CreateCommonModel();
                if (spawnedModel != 0) {
                    spawnedModel->flags = 1;
                    spawnedModel->type = 7;
                    spawnedModel->spawnFlags |= 2;
                    spawnedModel->subtype = 0;
                    spawnedModel->variant = 0;
                    spawnedModel->position.coordinates = blast;
                    spawnedModel->spawn.values.spawnValue = 64;
                    spawnedModel->spawn.values.spawnValue2 = 0;
                }
                spawnedModel = CreateStageModel();
                if (spawnedModel != 0) {
                    spawnedModel->flags = 1;
                    spawnedModel->type = 3;
                    spawnedModel->variant = 0;
                    spawnedModel->spawnFlags |= 2;
                    spawnedModel->position.coordinates = blast;
                    spawnedModel->spawn.settings.spawnSetting = 0;
                    spawnedModel->spawn.settings.spawnSetting2 = 0;
                    spawnedModel->spawn.values.spawnValue2 = 4;
                }
                spawnedModel = CreateStageModel();
                if (spawnedModel != 0) {
                    spawnedModel->flags = 1;
                    spawnedModel->type = 3;
                    spawnedModel->spawnFlags |= 2;
                    spawnedModel->variant = 0;
                    spawnedModel->position.coordinates = self->position.coordinates;
                    spawnedModel->spawn.settings.spawnSetting = 0;
                    spawnedModel->spawn.settings.spawnSetting2 = 0;
                    spawnedModel->spawn.values.spawnValue2 = 4;
                }
            }
            self->pitchSpeed += 8;
            if ((int16_t)self->pitchSpeed > ANGLE_45) {
                self->pitchSpeed = ANGLE_45;
            }
            self->rotation.roll -= (int16_t)self->pitchSpeed >> 4;
            if (self->rotation.roll < -896) {
                self->rotation.roll = -896;
            }
            if (self->rotation.roll < -64) {
                self->velocity.y += 16;
            }
            self->position.components.y.value += self->velocity.y << 12;
            if (--data->timer == 0) {
                spawnedModel = CreateCommonModel();
                if (spawnedModel != 0) {
                    spawnedModel->flags = 1;
                    spawnedModel->spawnFlags |= 2;
                    spawnedModel->type = 7;
                    spawnedModel->subtype = 0;
                    spawnedModel->variant = 0;
                    spawnedModel->position.coordinates = self->position.coordinates;
                    spawnedModel->spawn.values.spawnValue = 512;
                    spawnedModel->spawn.values.spawnValue2 = 0;
                }
                SetStageFlag(STAGE_FLAG_NINO_SHIP_DOCK_SKOVOROD_WRECK_GONE);
                RemoveModel(self);
            }
            break;
    }
}
