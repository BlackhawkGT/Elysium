#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "golbesh_horokko.h"
#include "player.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "life_and_energy.h"
#include "horokko_state2.h"
#include "spawn_track.h"


/* 0x800E9228 */
void Horokko_Init(Actor *self)
{
    HorokkoData *data;
    int value;
    int life;
    int floorHeight;
    uint32_t result;
    data = (HorokkoData *)&self->data;
    result = AttachEntityModelVariant(self, &g_horokkoModelVariants[self->statsRow]);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 4;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags = self->engineFlags | (ENGINE_KEEP_ON_AREA_CHANGE | ENGINE_ALWAYS_IN_VIEW);
    life = (uint16_t)g_entityStats[self->type][self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_horokkoCollisionShape;
    self->extraCollisionShapes = g_horokkoExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->hitsLeft = 3;
    data->attackSignalData.attackSignal = 0x1e;
    floorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = floorHeight + 180;
    data->mode = g_horokkoStartModes[self->variant & 0xf];
    value = FindAreaSignalForEntity(self, 0);
    data->areaSignal = value;
    switch (self->statsRow) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            Golbesh_SpawnAttachedFlame(self, 0, 140);
            Golbesh_SpawnAttachedFlame(self, 1, 64);
            Golbesh_SpawnAttachedFlame(self, 3, 64);
            break;
    }
    value = self->index;
    ENTITY_START_STATE(self, 1);
    MarkEntityCell((uint32_t)value, 0);
}

/* 0x800EA004 */
void Horokko_StartMovingForward(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    self->animation = 1;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = -384;
    self->acceleration.z = -16;
    data->turnDirectionData.turnDirection = NEXT_RANDOM2() & 1;
    ResetScale(self);
    self->engineFlags = self->engineFlags & ~ENGINE_ALWAYS_IN_VIEW;
    data->attackSignalData.attackSignal = 0x1e;
}

/* 0x800F0B68 */
CollisionShape g_horokkoCollisionShape = { -32, 32, -160, 0, -32, 32 };

#include "entity_stats.h"

/* 0x800EB5AC */
void Horokko_ExplodeAndDropPickups(Actor *self)
{
    short timer;
    HorokkoData *data = HOROKKO_DATA(self);
    Model *explosion;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->tint = ENTITY_TINT_FLASH;
    if (self->step == 0) {
        self->step = 1;
        data->extra.timer = 20;
        if (self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        } else {
            data->extra.timer = 8;
        }
        self->acceleration.y = 64;
        self->animation = 2;
        explosion = CreateCommonModel();
        if (explosion != 0) {
            uint8_t spawnFlags = explosion->spawnFlags;
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 0;
            explosion->spawnFlags = spawnFlags | 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units - 96;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 0x30;
            explosion->spawn.values.spawnValue2 = data->extra.timer;
        }
        CountEnemyDefeat();
    }
    if ((data->extra.timer & 1) != 0) {
        self->tint = 0x4214;
    }
    if (data->extra.timer < 5) {
        data->status |= HOROKKO_NO_LOCK_ON;
    }
    timer = data->extra.timer - 1;
    data->extra.timer = timer;
    if (timer == 0) {
        EntityStats *stats = &g_entityStats[self->type][self->statsRow];
        DropPickups(&self->position.coordinates, stats->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal((struct EntityBody *)self, (int)self->velocity.x, (int)self->velocity.y, (int)self->velocity.z);
    if (self->airborne != 0) {
        self->velocity.y += self->acceleration.y;
    }
    Golbesh_MoveWithCollision(self);
    if (((signed char)self->wasAirborne != 0) && (self->airborne == 0)) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x800EB798 */
void Horokko_SinkIntoGround(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int floorHeight;
    uint32_t zone;
    uint32_t randomValue;
    PartPosition *partPosition;
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->step == 0) {
        self->animation = 4;
        data->extra.timer = 0;
        PlaySoundAt(SOUND_SINK_INTO_GROUND, &self->position.coordinates);
        self->step = 1;
        return;
    }
    self->position.components.y.value = (uint32_t)self->position.components.y.value + 0x100000;
    floorHeight = GetEntityFloorHeight((EntityBody *)self);
    if (data->extra.timer % 3 == 0) {
        zone = GetMapCellZone(&self->position.coordinates);
        randomValue = NEXT_RANDOM2();
        partPosition = GetModelPartPosition(self, (randomValue & 3) + 1);
        SpawnSmokePuffVariant5At(partPosition->x, (int32_t)((uint32_t)floorHeight - 10), partPosition->z, zone);
        if (data->extra.timer == 0) {
            SpawnEffectUnitByKind(self->position.components.x.parts.units, floorHeight,
                                  self->position.components.z.parts.units, zone);
            SpawnEffectUnitByKind(self->position.components.x.parts.units, floorHeight,
                                  self->position.components.z.parts.units, zone);
        }
    }
    data->extra.timer++;
    if (floorHeight < self->position.components.y.parts.units - 180) {
        UntrackSpawn(self);
        RemoveActor(self);
    }
}

extern void (*g_horokkoStates[6])(struct Actor *self);
extern uint32_t g_horokkoHitFlags[8];

/* 0x800E9720 */
void UpdateHorokko(Actor *self)
{
    HorokkoData *data;
    int hitState;
    PartPosition *bodyPosition;
    uint32_t noLockOn;
    uint32_t hitKind;
    uint32_t damage;
    EntityStats *stats;
    self->previousAnimation = self->animation;
    data = (HorokkoData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_horokkoStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
        hitState = (signed char)data->status;
        stats = g_entityStats[self->type] + self->statsRow;
        bodyPosition = GetModelPartPosition(self, 0);
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((hitState & HOROKKO_NO_HIT_SPHERE) == 0) {
            noLockOn = (hitState & HOROKKO_NO_LOCK_ON) != 0 ? HIT_NO_LOCK_ON : 0;
            if (self->state != 4) {
                if ((hitState & HOROKKO_HURTS_ON_TOUCH) == 0) {
                    if ((hitState & HOROKKO_ATTACKING) == 0) {
                        damage = stats->contactDamage;
                        hitKind = HIT_BODY;
                    } else {
                        damage = stats->attackDamage;
                        hitKind = 0x180000;
                    }
                    AddHitSphere(
                        &bodyPosition->x, &data->hit,
                        (uint32_t)self->index << 24 |
                            ((noLockOn | (HIT_COMPARE_STRENGTH | HIT_CLASS_ENEMY)) & 0x00ffffffu) |
                            (((uint32_t)stats->hitStrength << 9 | HIT_RECORD_ATTACKER_DIRECTION) & 0x00ffffffu) | 0x12,
                        hitKind | g_horokkoHitFlags[self->statsRow] | damage);
                } else {
                    AddHitSphere(&bodyPosition->x, &data->hit,
                                 (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x200012),
                                 g_horokkoHitFlags[self->statsRow] |
                                     ((stats->stunDamage | HIT_FROM_PLAYER) & 0x00ffffffu));
                }
            } else {
                AddHitSphere(&bodyPosition->x, &data->hit,
                             (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                                 (HIT_RECORD_ATTACKER_DIRECTION | 0x12),
                             HIT_TOUCH);
            }
        }
        if (*(uint16_t *)&self->state != 3) {
            AddShadow((struct EntityBody *)self, 48, 352, 0);
        }
    }
}
