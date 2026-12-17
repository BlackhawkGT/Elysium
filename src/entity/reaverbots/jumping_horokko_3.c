#include "game_functions.h"
#include "entity.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "flag_names.h"
#include "player.h"
#include "state_tables.h"
#include "entity_stats.h"
#include "hit_record.h"
#include "golbesh_horokko.h"
#include "random.h"
#include "player_struct.h"
#include "actor_animation_status.h"
#include "struct_copies.h"
#include "jumping_horokko_callbacks.h"
#include "gameplay_state.h"
#include "entity_views.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "life_and_energy.h"

extern uint32_t g_jumpingHorokkoHitFlags[];
extern ActorFunc g_jumpingHorokkoStates[];

/* 0x800E7984 */
void UpdateJumpingHorokko(Actor *self)
{
    HorokkoData *data;
    int hitState;
    PartPosition *bodyPosition;
    uint32_t noLockOn;
    uint32_t hitKind;
    uint32_t damage;
    EntityStats *stats;
    data = HOROKKO_DATA(self);
    g_jumpingHorokkoStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
        hitState = (signed char)data->status;
        stats = &g_entityStats[self->type][self->statsRow];
        bodyPosition = GetModelPartPosition(self, 0);
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((hitState & HOROKKO_NO_HIT_SPHERE) == 0) {
            noLockOn = ((hitState & HOROKKO_NO_LOCK_ON) != 0) << 19;
            if (self->state != 3) {
                if ((hitState & HOROKKO_HURTS_ON_TOUCH) == 0) {
                    if ((hitState & HOROKKO_ATTACKING) == 0) {
                        damage = stats->contactDamage;
                        hitKind = HIT_BODY;
                    } else {
                        damage = stats->attackDamage;
                        hitKind = 0x180000;
                    }
                    AddHitSphere(&bodyPosition->x, &data->hit,
                                 (uint32_t)self->index << 24 |
                                     ((noLockOn | (HIT_COMPARE_STRENGTH | HIT_CLASS_ENEMY)) & 0x00ffffffu) |
                                     ((stats->hitStrength << 9 | HIT_RECORD_ATTACKER_DIRECTION) & 0x00ffffffu) | 0x12,
                                 hitKind | g_jumpingHorokkoHitFlags[self->statsRow] | damage);
                } else {
                    AddHitSphere(&bodyPosition->x, &data->hit,
                                 (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x200012),
                                 g_jumpingHorokkoHitFlags[self->statsRow] |
                                     ((stats->stunDamage | HIT_FROM_PLAYER) & 0x00ffffffu));
                }
            } else {
                AddHitSphere(&bodyPosition->x, &data->hit,
                             (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                                 (HIT_RECORD_ATTACKER_DIRECTION | 0x12),
                             HIT_TOUCH);
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            AddShadow((struct EntityBody *)self, 48, 352, 0);
        }
    }
}

/* 0x800E944C */
void JumpingHorokko_AttackPlayer(Actor *self)
{
    /* This position is prepared but never passed to the shot. */
    EntityPosition playerPosition;
    HorokkoData *data = HOROKKO_DATA(self);
    Player *player = &g_player;
    SceneObject *shot;
    Unit *muzzleFlash;
    uint32_t playerHeading;
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->animation = 3;
            NEXT_RANDOM2();
            data->waitTimer = g_jumpingHorokkoCooldowns[g_randomSeed & 0xf];
            self->phase++;
            break;
        case 1:
            playerHeading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, playerHeading, 32);
            RaiseAreaSignal((int)(signed char)data->attackSignalData.attackSignal, 1);
            if (self->animationFrame == 11) {
                playerPosition.x.value = player->position.components.x.value;
                playerPosition.y.value = player->position.components.y.value - 0x640000;
                playerPosition.z.value = player->position.components.z.value;
                shot = CreateStageObject();
                if (shot != 0) {
                    shot->flags = 1;
                    shot->type = 7;
                    shot->variant = 1;
                    shot->position.components.x.value = self->position.components.x.value;
                    shot->position.components.y.value = self->position.components.y.value - 0x400000;
                    shot->position.components.z.value = self->position.components.z.value;
                    shot->rotation.pitch = 0;
                    shot->rotation.heading = self->rotation.heading;
                    shot->rotation.roll = 0;
                    shot->moveHeading = 32;
                    shot->velocity.x = 0;
                    shot->velocity.y = -256;
                    shot->velocity.z = -512;
                    shot->acceleration.y = 32;
                    shot->spawn.values.spawnValue = g_entityStats[self->type][self->statsRow].shotDamage;
                    shot->spawn.values.spawnValue2 = 0x161;
                }
                muzzleFlash = CreateCommonUnit();
                if (muzzleFlash != 0) {
                    muzzleFlash->flags = 3;
                    muzzleFlash->type = 0;
                    muzzleFlash->variant = 3;
                    muzzleFlash->spawnFlags |= 2;
                    muzzleFlash->position.x = shot->position.components.x.parts.units;
                    muzzleFlash->position.y = shot->position.components.y.parts.units;
                    muzzleFlash->position.z = shot->position.components.z.parts.units;
                    muzzleFlash->spawn.values.spawnValue = 0xc0;
                }
                self->phase++;
            }
            break;
        case 2:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800E8918 */
void JumpingHorokko_ShakeThenLunge(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->animation = 0;
            data->extra.timer = 90;
            NEXT_RANDOM2();
            data->waitTimer = g_jumpingHorokkoCooldowns[g_randomSeed & 0xf];
        case 1:
            self->rotation.heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            self->scale.x = (data->extra.timer & 1) * 32 + 512;
            self->scale.y = 512 - (data->extra.timer & 1) * 32;
            self->scale.z = (data->extra.timer & 1) * 32 + 512;
            if (--data->extra.timer == 0) {
                ENTITY_START_PHASE(self, 2);
                ResetScale(self);
            }
            break;
        case 2:
            ENTITY_START_PHASE(self, 3);
            self->animation = 2;
            self->rotation.heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            ACTOR_DATA(self)->velocity.xy = 0;
            self->velocity.z = -768;
            data->extra.timer = 15;
            PlaySoundAt(SOUND_HOROKKO_LUNGE, &self->position.coordinates);
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (--data->extra.timer == 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            data->status |= HOROKKO_ATTACKING;
    }
    g_gameplayState.attackClaimFlags.frames.current |= 1;
}

/* 0x800E9A3C */
void JumpingHorokko_ExplodeAndDropPickups(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    EntityStats *stats;
    Model *explosion;
    HorokkoData *data = HOROKKO_DATA(self);
    self->tint = ENTITY_TINT_FLASH;
    Golbesh_ReadCollisionFlags(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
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
        CountEnemyDefeat();
    }
    if ((data->extra.timer & 1) != 0) {
        self->tint = 0x4214;
    }
    if (data->extra.timer < 5) {
        data->status |= HOROKKO_NO_LOCK_ON;
    }
    if (--data->extra.timer == 0) {
        stats = g_entityStats[self->type] + self->statsRow;
        DropPickups(&self->position.coordinates, stats->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    if (self->airborne != 0) {
        self->velocity.y += self->acceleration.y;
    }
    Golbesh_MoveWithCollisionAndBody(self);
    if ((signed char)self->wasAirborne != 0 && (self->airborne == 0)) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x800E9C7C */
void JumpingHorokko_SinkIntoGround(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int floorHeight;
    uint32_t zone;
    PartPosition *partPosition;
    EntityPosition *position = &self->position.coordinates;
    HorokkoData *data = HOROKKO_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = *position;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if (self->step == 0) {
        self->animation = 4;
        data->extra.timer = 0;
        PlaySoundAt(SOUND_SINK_INTO_GROUND, position);
        self->step = 1;
        return;
    }
    self->position.components.y.value += 0x100000;
    floorHeight = GetEntityFloorHeight(self);
    if (data->extra.timer % 3 == 0) {
        zone = GetMapCellZone(position);
        NEXT_RANDOM2();
        partPosition = GetModelPartPosition(self, (g_randomSeed & 3) + 1);
        SpawnSmokePuffVariant5At(partPosition->x, floorHeight - 10, partPosition->z, zone);
        if (data->extra.timer == 0) {
            SpawnEffectUnitByKind(self->position.components.x.parts.units, floorHeight,
                                  self->position.components.z.parts.units, zone);
            SpawnEffectUnitByKind(self->position.components.x.parts.units, floorHeight,
                                  self->position.components.z.parts.units, zone);
        }
    }
    data->extra.timer++;
    if (floorHeight < self->position.components.y.parts.units - 180) {
        RemoveActor(self);
    }
}
