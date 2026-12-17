#include "juunid_work.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "entity_allocators.h"
#include "life_and_energy.h"

/* 0x800F216C */
void Juunid_Init(Model *self)
{
    EntityStats *stats;
    JuunidMotionWork *motion = JUUNID_MOTION(self);
    ShortVector *acceleration = &motion->acceleration;
    TwoHitData *hits = (TwoHitData *)&self->data;
    int attached;
    int life;
    self->variant = 1;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    stats = VariantStatsOf(self->type);
    life = stats->life;
    self->collisionShape = &g_juunidCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->spawn.values.spawnValue = (uint16_t)self->spawn.settings.spawnSetting * 0x200 - 0x85;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(hits, &self->data.words[3]);
    ZeroWordRange(motion, &motion->pitchAcceleration);
    hits->hit.x = self->position.components.x.parts.units;
    hits->hit.z = self->position.components.z.parts.units;
    hits->hit.flags = 0;
    hits->secondHit.x = self->position.components.x.parts.units;
    hits->secondHit.z = self->position.components.z.parts.units;
    hits->secondHit.flags = 0;
    motion->pitchSpeed = 2048;
    self->spawn.values.spawnValue = self->position.components.y.parts.units;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F2E78 */
void Juunid_ExplodeAndDropPickups(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    unsigned int phase;
    short value;
    Model *deathEffect;
    JuunidMotionWork *motion = JUUNID_MOTION(self);
    phase = self->phase;
    self->tint = ENTITY_TINT_FLASH;
    if (phase == 0) {
        self->phase = 1;
        self->velocity.y = 0;
        self->velocity.z = 0;
        motion->acceleration.x = 40;
        CountEnemyDefeat();
        deathEffect = CreateCommonModel();
        if (deathEffect != 0) {
            deathEffect->flags = 1;
            deathEffect->type = 8;
            deathEffect->variant = 0;
            deathEffect->spawnFlags |= 2;
            deathEffect->position.components.x.parts.units = self->position.components.x.parts.units;
            deathEffect->position.components.y.parts.units = self->position.components.y.parts.units;
            deathEffect->position.components.z.parts.units = self->position.components.z.parts.units;
            deathEffect->spawn.values.spawnValue = motion->acceleration.z;
            deathEffect->spawn.values.spawnValue2 = (uint16_t)motion->acceleration.x;
        }
        self->travelHeadingData.rollStep = self->travelHeadingData.rollStep >> 1;
    }
    if ((motion->behaviorFlags & JUUNID_ROLLING) != 0) {
        if (self->velocity.x > 0) {
            value = self->velocity.x - self->travelHeadingData.rollStep;
            self->velocity.x = value;
            self->rotation.roll += value;
        } else {
            self->rotation.roll += self->travelHeadingData.rollStep;
        }
    }
    if (((uint16_t)motion->acceleration.x & 1) != 0) {
        self->tint = 0x4214;
    }
    if (motion->acceleration.x < 25) {
        motion->behaviorFlags |= JUUNID_NO_LOCK_ON;
    }
    value = motion->acceleration.x - 1;
    motion->acceleration.x = value;
    if (value == 0) {
        DropPickups(&self->position.coordinates, (uint32_t)g_entityVariantStats[self->type]->dropTable);
        RemoveModel(self);
        return;
    }
    MovePositionAtHeading(&self->position.coordinates, (int)self->moveHeading, 0, (int)self->velocity.y,
                          (int)self->velocity.z);
    Juunid_MoveWithCollision(self);
}
