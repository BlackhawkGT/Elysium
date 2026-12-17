#include "angles.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frongel.h"
#include "game_functions.h"
#include "game_globals.h"
#include "models_misc.h"
#include "player.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "save_data.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "callbacks_entity.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "random.h"
#include "struct_copies.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "life_and_energy.h"

/* 0x800F74BC */
void Frongel_Variant1_Init(Actor *self)
{
    FrongelData *data;
    EntityStats *stats;
    Actor *spawnedActor;
    Unit *spawnedUnit;
    int life;
    int angleIndex;
    uint8_t modelVariant;
    modelVariant = 0;
    data = FRONGEL_DATA(self);
    self->flags |= ENTITY_VISIBLE;
    if (self->variant & 0x10) {
        modelVariant = 1;
    }
    if (AttachEntityModelVariant(self, &modelVariant) == 0) {
        RemoveActor(self);
        return;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    self->collisionShape = &g_frongelVariant1CollisionShape;
    self->extraCollisionShapes = g_frongelVariant1ExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->movement.swing.swingFrom = 0;
    data->glow = 0;
    if (modelVariant != 0 && (spawnedUnit = CreateStageUnit()) != 0) {
        spawnedUnit->flags = 1;
        spawnedUnit->type = 0x10;
        spawnedUnit->variant = 1;
        spawnedUnit->spawnFlags |= 2;
        spawnedUnit->spawn.settings.spawnSetting = self->index;
        spawnedUnit->spawn.settings.spawnSetting2 = 0;
        spawnedUnit->position.x = 0;
        spawnedUnit->position.y = -80;
        spawnedUnit->position.z = 0;
        spawnedUnit->spawn.values.spawnValue2 = 0x20;
        data->glow = spawnedUnit->index;
    }
    if (self->variant & 0x40) {
        if (self->variant & 0x20) {
            data->movement.swing.swingTo = 48;
        } else {
            data->movement.swing.swingTo = 176;
        }
    } else {
        data->movement.swing.swingTo = 0;
    }
    data->hurtTimer = self->rotation.heading;
    data->swingHeight = 0;
    data->waitingData.swingReversed = 0;
    if (self->variant & 0xf) {
        if (self->variant & 0x80) {
            data->waitingData.swingReversed = 1;
        } else if ((self->variant & 0x20) && (spawnedActor = CreateActor()) != 0) {
            spawnedActor->flags = 1;
            spawnedActor->type = 0x31;
            spawnedActor->spawnFlags |= 2;
            spawnedActor->subtype = 1;
            spawnedActor->variant = 0x80 | self->variant;
            *(uint32_t *)&spawnedActor->rotation = *(uint32_t *)&self->rotation;
            *(uint32_t *)&spawnedActor->rotation.roll = *(uint32_t *)&self->rotation.roll;
            angleIndex = (uint32_t)(self->rotation.heading + ANGLE_90) >> 6 & 0x3f;
            spawnedActor->position.components.x.parts.units =
                ((int32_t)((uint32_t)g_sinTable64[angleIndex] << 8) >> 12) + self->position.components.x.parts.units;
            spawnedActor->position.components.z.parts.units =
                ((int32_t)((uint32_t)g_cosTable64[angleIndex] << 8) >> 12) + self->position.components.z.parts.units;
            spawnedActor->position.components.y.parts.units = self->position.components.y.parts.units;
            spawnedActor->spawn.spawnSettings = self->spawn.spawnSettings;
            spawnedActor->spawn.settings.spawnSetting4 = self->index - ACTOR_FIRST_INDEX;
            self->spawn.settings.spawnSetting4 = spawnedActor->index - ACTOR_FIRST_INDEX;
        }
    }
    *(short *)&self->spawn.spawnSettings = (signed char)self->spawn.settings.spawnSetting * 0x100;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F6B28 */
void Frongel_MandaRuins_KnockedBack(Actor *self)
{
    FrongelData *data = FRONGEL_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->behaviorFlags = 0x4e;
            self->animation = 7;
            self->velocity.z = 256;
            self->velocity.y =
                -(((g_randomSeed = ((g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR)) & 0x3f) + 256);
            self->acceleration.y = 64;
            self->rotation.heading = data->swingHeight + ANGLE_180;
            self->rotation.pitch = 0;
            self->rotation.roll = 0;
            self->airborne = 1;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            ResetScale(self);
            break;
        case 1:
            Frongel_MandaRuins_FallAndBounce(self, (int)self->rotation.heading);
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->velocity.z = 0;
                self->animation = 8;
                if (self->life < 0) {
                    ENTITY_START_STATE(self, 3);
                    return;
                }
                self->step = 7;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F5C20 */
void Frongel_MandaRuins_Init(Actor *self)
{
    FrongelData *data;
    EntityStats *stats;
    int life;
    data = FRONGEL_DATA(self);
    self->flags |= ENTITY_VISIBLE;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    self->maxLife = (uint16_t)life;
    self->life = (uint16_t)life;
    self->collisionShape = &g_frongelCollisionShape;
    self->spawn.settings.spawnSetting -= ACTOR_FIRST_INDEX;
    self->extraCollisionShapes = g_frongelExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    self->spawn.settings.spawnSetting3 = (uint8_t)(0xff / ((signed char)self->spawn.settings.spawnSetting2 + 1));
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->movement.signals.areaSignal = (uint8_t)FindAreaSignal(0x20, 0x24, 0);
    data->movement.signals.mode = 0;
    data->countdown = 0;
    data->hurtTimer = 0;
    data->glow = 32;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F8FCC */
void Frongel_Variant1_Die(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    Model *explosion;
    FrongelData *data = FRONGEL_DATA(self);
    Frongel_Variant1_ReadCollisionFlags(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_FLASH;
    self->wasAirborne = (signed char)self->airborne;
    self->wasOnEntity = self->onEntity;
    if (self->phase == 0) {
        self->phase = 1;
        if ((signed char)self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            data->timer = 40;
        } else {
            data->timer = 8;
        }
        self->acceleration.y = 64;
        self->animation = 8;
        CountEnemyDefeat();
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
            explosion->spawn.values.spawnValue2 = data->timer;
        }
        if ((self->variant & 0x20) != 0) {
            g_actors[(signed char)self->spawn.settings.spawnSetting4].spawn.settings.spawnSetting3 = 1;
        }
    }
    if ((data->timer & 1) != 0) {
        self->tint = 0x4214;
    }
    if (data->timer < 25) {
        data->swingBits |= FRONGEL_NO_LOCK_ON;
    }
    if (--data->timer == 0) {
        DropPickups(&self->position.coordinates, g_entityStats[self->type]->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    if ((signed char)self->airborne != 0) {
        self->velocity.y += self->acceleration.y;
    }
    Frongel_Variant1_MoveWithCollision(self);
    if ((signed char)self->wasAirborne != 0 && (signed char)self->airborne == 0) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x80105144 */
CollisionShape g_frongelCollisionShape = {
    -32, 32, -160, 0, -32, 32,
};

/* 0x80107D80 */
CollisionShape g_frongelVariant1CollisionShape = {
    -32, 32, -160, 0, -32, 32,
};
