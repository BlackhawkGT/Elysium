#include "amistal_states.h"
#include "common_unit_work.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "geetz_wingtip_trail_work.h"
#include "machines_small.h"
#include "player.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "state_tables.h"

/* 0x800F4200 */
uint32_t Amistal_TakeDamage(Actor *self)
{
    uint32_t hit;
    int damage;
    int died;
    int hitDamage;
    hit = AMISTAL_DATA(self)->hit.flags;
    hitDamage = hit & HIT_DAMAGE;
    if ((hit & HIT_DAMAGE) != 0) {
        damage = 0;
        if ((hit & (HIT_KNOCKDOWN | HIT_HEAVY)) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            damage = hitDamage;
        } else if ((hit & HIT_FROM_PLAYER) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            damage = hitDamage;
        }
        if ((hit & HIT_STRENGTH_RESULT) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            damage = hitDamage;
        }
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            ENTITY_START_STATE(self, 2);
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x800F3D9C */
void Amistal_Init(Actor *self)
{
    AmistalData *data = AMISTAL_DATA(self);
    EntityStats *stats;
    int life;
    int attached;
    attached = AttachEntityModelVariant(self, 0);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->scale.x = 512;
    self->scale.y = 512;
    self->scale.z = 512;
    self->animation = 0;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life << 2;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_amistalCollisionShape;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->spawnTimer = 30;
    ENTITY_START_STATE(self, 1);
    MarkEntityCell((uint32_t)self->index, 0);
}

/* 0x800F3EEC */
void Amistal_SpawnSmallAmistals(Actor *self)
{
    short spawnTimer;
    uint16_t heading;
    int playerCellX;
    Model *smallAmistal;
    int playerCellZ;
    AmistalData *data = AMISTAL_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        ENTITY_START_PHASE(self, 1);
        self->tint = ENTITY_TINT_NORMAL;
        self->animation = 0;
    }
    spawnTimer = data->spawnTimer - 1;
    data->spawnTimer = spawnTimer;
    if (spawnTimer == -1) {
        data->spawnTimer = 30;
        playerCellX = PLAYER_DATA(&g_player)->player.position.components.x.parts.units + 0x8000 >> 9;
        playerCellZ = PLAYER_DATA(&g_player)->player.position.components.z.parts.units + 0x8000 >> 9;
        if (((((signed char)self->spawn.settings.spawnSetting <= playerCellX) &&
              ((signed char)self->spawn.settings.spawnSetting2 >= playerCellX)) &&
             ((signed char)self->spawn.settings.spawnSetting3 <= playerCellZ)) &&
            (((signed char)self->spawn.settings.spawnSetting4 >= playerCellZ && (g_smallAmistalCount < 16)))) {
            g_smallAmistalCount++;
            smallAmistal = CreateStageModel();
            if (smallAmistal != 0) {
                smallAmistal->spawnFlags |= 2;
                smallAmistal->flags = 1;
                smallAmistal->type = 0x2b;
                smallAmistal->subtype = 0;
                smallAmistal->variant = 0;
                smallAmistal->statsRow = 0;
                smallAmistal->position = self->position;
                smallAmistal->rotation.pitch = 0;
                smallAmistal->position.components.y.parts.units -= 96;
                heading = self->rotation.heading;
                smallAmistal->rotation.roll = 0;
                smallAmistal->rotation.heading = heading;
                PlaySoundAt(SOUND_SMALL_AMISTAL_SPAWN, &smallAmistal->position.coordinates);
            }
        }
    }
    self->rotation.roll += 32;
}

/* 0x800F4060 */
void Amistal_Flinch(Actor *self)
{
    AmistalData *data = AMISTAL_DATA(self);
    if (self->phase == 0) {
        data->status = 3;
        ENTITY_START_PHASE(self, 1);
        self->tint = ENTITY_TINT_NORMAL;
        self->animation = 1;
    }
    if ((signed char)self->animationStatus < 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800FE7C0 */
CollisionShape g_amistalCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800EECA4 */
void UpdateAmistal(Actor *self)
{
    AmistalData *data;
    EntityStats *stats;
    PartPosition *partPosition;
    int status;
    self->previousAnimation = self->animation;
    data = AMISTAL_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_amistalStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
        stats = g_entityStats[self->type];
        status = (signed char)data->status;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((status & 1) == 0) {
            partPosition = GetModelPartPosition(self, 0);
            AddHitSphere(
                &partPosition->x, &data->hit,
                (uint32_t)self->index << 24 |
                    (((uint32_t)stats->hitStrength << 9 | (HIT_RECORD_ATTACKER_DIRECTION | 0x500000)) & 0x00ffffffu) |
                    (uint32_t)(stats->stunDamage >> 2),
                stats->contactDamage | HIT_BODY);
        }
    }
}

/* 0x800F3E7C */
void Amistal_RunStep(Actor *self)
{
    AmistalData *data = AMISTAL_DATA(self);
    self->tint = ENTITY_TINT_NORMAL;
    g_amistalSteps[self->step](self);
    if ((data->status & 2) == 0) {
        Amistal_TakeDamage(self);
    }
}

/* 0x800F40AC */
void Amistal_Die(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    AmistalData *data = AMISTAL_DATA(self);
    Model *model;
    self->tint = ENTITY_TINT_FLASH;
    if (self->step == 0) {
        self->step = 1;
        self->animation = 2;
        data->deathTimerData.deathTimer = 20;
        self->velocity.x = 0;
        self->velocity.y = 0;
        self->velocity.z = 0;
        self->acceleration.y = 64;
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 8;
            model->variant = 0;
            model->spawnFlags |= 2;
            model->position.components.x.parts.units = self->position.components.x.parts.units;
            model->position.components.y.parts.units = self->position.components.y.parts.units - 96;
            model->position.components.z.parts.units = self->position.components.z.parts.units;
            model->spawn.values.spawnValue = 0x30;
            model->spawn.values.spawnValue2 = (uint16_t)data->deathTimerData.deathTimer;
        }
    }
    if (((uint16_t)data->deathTimerData.deathTimer & 1) != 0) {
        self->tint = 0x4214;
    }
    data->deathTimerData.deathTimer--;
    if (data->deathTimerData.deathTimer == 0) {
        DropPickups(&self->position.coordinates, (uint32_t)g_entityStats[self->type]->dropTable);
        RemoveActor(self);
    }
}
