#include "frame_counter.h"
#include "actor_animation_status.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "norieibi.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "entity_stats.h"
#include "math_macros.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "life_and_energy.h"

/* 0x800F075C */
void Norieibi_Variant1_Flop(Actor *self)
{
    NorieibiVariant1Data *data = NORIEIBI_VARIANT_1_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        self->phase = 1;
        self->animation = 1;
        data->animationFrame = 0;
        self->velocity.x = 0;
        self->velocity.z = -64;
        self->acceleration.y = 128;
        self->velocity.y = (NEXT_RANDOM2() & 0xff) | (uint16_t)-512;
        self->airborne = 1;
    }
    if ((data->wallHits & 4) != 0) {
        self->velocity.y = (NEXT_RANDOM2() & 0xff) | (uint16_t)-512;
        if ((NEXT_RANDOM2() & 1) != 0) {
            self->rotation.heading += 128;
        } else {
            self->rotation.heading -= 128;
        }
        if ((NEXT_RANDOM2() & 1) != 0) {
            self->velocity.z = -self->velocity.z;
        }
        PlaySoundAt(SOUND_SMALL_NORIEIBI_FLOP, &self->position.coordinates);
    }
    MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, (int)self->velocity.y, 0);
    self->velocity.y += self->acceleration.y;
}

/* 0x800EF720 */
void Norieibi_ExplodeAndDropPickups(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    NorieibiData *data;
    EntityStats *stats;
    Model *explosion;
    int speed;

    self->tint = ENTITY_TINT_FLASH;
    data = NORIEIBI_DATA(self);
    if (self->phase == 0) {
        self->phase = 1;
        if ((signed char)g_playerUnderwater != 1) {
            if ((signed char)self->airborne == 0) {
                self->velocity.x = 0;
                self->velocity.y = 0;
                self->velocity.z = 0;
            }
        } else {
            speed = self->velocity.y;
            if (ABS(speed) > 64) {
                if (self->velocity.y < 0)
                    self->velocity.y = -64;
                else
                    self->velocity.y = 64;
            }
            self->animation = 8;
        }
        data->extra.timer = 20;
        CountEnemyDefeat();
        Norieibi_CountDownSiblings(self);
    }
    if ((data->extra.timer & 3) != 0) {
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 0x30;
            explosion->spawn.values.spawnValue2 = 1;
        }
    }
    if ((signed char)g_playerUnderwater == 1 && (g_frameCounter & 0xf) == 0)
        PlaySoundAt(SOUND_NORIEIBI_DEFEAT_UNDERWATER, &self->position.coordinates);
    if ((data->extra.timer & 1) != 0)
        self->tint = 0x4214;
    if (data->extra.timer < 5)
        data->status |= NORIEIBI_NO_LOCK_ON;
    if (--data->extra.timer == 0) {
        ClearCollisionLinksForOwner(self);
        stats = g_entityStats[self->type];
        stats += self->statsRow;
        DropPickups(&self->position.coordinates, stats->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal(self, self->velocity.x, self->velocity.y, self->velocity.z);
    if ((signed char)self->airborne != 0)
        self->velocity.y += self->acceleration.y;
    Norieibi_MoveWithCollision(self);
    if ((signed char)self->wasAirborne != 0 && (signed char)self->airborne == 0) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x800F08E8 */
void Norieibi_Variant1_ExplodeAndDropPickups(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    NorieibiVariant1Data *data;
    EntityStats *stats;
    Model *explosion;
    int speed;

    self->tint = ENTITY_TINT_FLASH;
    data = NORIEIBI_VARIANT_1_DATA(self);
    if (self->phase == 0) {
        self->phase = 1;
        if ((signed char)g_playerUnderwater != 1) {
            if ((signed char)self->airborne == 0) {
                self->velocity.x = 0;
                self->velocity.y = 0;
                self->velocity.z = 0;
            }
        } else {
            speed = self->velocity.y;
            if (ABS(speed) > 64) {
                if (self->velocity.y < 0)
                    self->velocity.y = -64;
                else
                    self->velocity.y = 64;
            }
            self->animation = 8;
        }
        data->extra.timer = 20;
        CountEnemyDefeat();
        Norieibi_CountDownAndNumberSiblings(self);
    }
    if ((data->extra.timer & 3) != 0) {
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 0x30;
            explosion->spawn.values.spawnValue2 = 1;
        }
    }
    if ((data->extra.timer & 1) != 0)
        self->tint = 0x4214;
    if (data->extra.timer < 5)
        data->status |= NORIEIBI_NO_LOCK_ON;
    if (--data->extra.timer == 0) {
        ClearCollisionLinksForOwner(self);
        stats = g_entityStats[self->type];
        stats += self->statsRow;
        DropPickups(&self->position.coordinates, stats->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal(self, self->velocity.x, self->velocity.y, self->velocity.z);
    if ((signed char)self->airborne != 0)
        self->velocity.y += self->acceleration.y;
    Norieibi_Variant1_MoveWithCollision(self);
    if ((signed char)self->wasAirborne != 0 && (signed char)self->airborne == 0) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}
