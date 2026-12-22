#include "angles.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "golbesh_horokko.h"
#include "horokko_attack.h"
#include "horokko_contacts.h"
#include "horokko_state2.h"
#include "life_and_energy.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "struct_copies.h"
#include "spawn_track.h"


/* 0x800F0B68 */
CollisionShape g_horokkoCollisionShape = { -32, 32, -160, 0, -32, 32 };

extern void (*g_horokkoStates[6])(struct Actor *self);
extern uint32_t g_horokkoHitFlags[8];

/* 0x800EB064 */
void Horokko_AttackPlayer(Actor *self)
{
    SceneObject *shot;
    Unit *flash;
    uint32_t heading;
    HorokkoData *data = HOROKKO_DATA(self);
    Player *player = &PLAYER_DATA(&g_player)->player;
    EntityPosition playerPosition;
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->animation = 3;
            NEXT_RANDOM2();
            data->waitTimer = g_horokkoWaitTimes[g_randomSeed & 0xf];
            self->phase++;
            break;
        case 1:
            heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, (uint32_t)heading, 32);
            RaiseAreaSignal((int)data->areaSignal, 1);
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
                    shot->spawn.values.spawnValue = (uint16_t)g_entityStats[self->type][self->statsRow].shotDamage;
                    shot->spawn.values.spawnValue2 = 0xffff;
                }
                flash = CreateCommonUnit();
                if (flash != 0) {
                    flash->flags = 3;
                    flash->type = 0;
                    flash->variant = 3;
                    flash->spawnFlags |= 2;
                    flash->position.x = shot->position.components.x.parts.units;
                    flash->position.y = shot->position.components.y.parts.units;
                    flash->position.z = shot->position.components.z.parts.units;
                    flash->spawn.values.spawnValue = 0xc0;
                }
                self->phase++;
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800E93D0 */
void Horokko_SpawnAttachedFlame(Actor *self, int part, int size)
{
    Unit *unit;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 0x10;
        unit->spawnFlags |= 2;
        unit->variant = 1;
        unit->spawn.settings.spawnSetting = self->index;
        unit->spawn.settings.spawnSetting2 = part;
        unit->spawn.values.spawnValue2 = size;
        unit->position.x = 0;
        unit->position.y = 0;
        unit->position.z = 0;
    }
}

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
            Horokko_SpawnAttachedFlame(self, 0, 140);
            Horokko_SpawnAttachedFlame(self, 1, 64);
            Horokko_SpawnAttachedFlame(self, 3, 64);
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

/* 0x800EB3A8 */
uint32_t Horokko_MoveWithCollision(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    int result;
    uint32_t collision;
    data->contact = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contact |= 1;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contact |= 2;
        }
        if ((data->status & HOROKKO_BOUNCES) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->contact |= 4;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->contact |= 1;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contact |= 2;
            }
        }
    }
    result = GetEntityFloorHeight(self);
    if (self->airborne == 0) {
        if (16 < result - self->position.components.y.parts.units) {
            data->contact |= 8;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
        return 0;
    }
    if (((data->status & HOROKKO_BOUNCES) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->contact |= 4;
    }
    return 0;
}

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
    Horokko_MoveWithCollision(self);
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

/* 0x800EB1C4 */
void Horokko_SetStepFromMode(Actor *self)
{
    uint8_t nextStep;
    nextStep = g_horokkoModeSteps[HOROKKO_DATA(self)->mode];
    self->step = nextStep;
    ENTITY_RESET_PHASE(self);
}

void SetStateFromVariantA(Actor *self)
{
    uint8_t nextStep;
    nextStep = g_abandonedMineHorokkoModeSteps[HOROKKO_DATA(self)->mode];
    self->step = nextStep;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EB2A4 */
int Horokko_ApplyHitDamage(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    uint32_t hit;
    int damage;
    int lifeLost;
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        lifeLost = 0;
        if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            data->turnSpeed = data->hitHeading;
            data->hitsLeft--;
            self->tint = ENTITY_TINT_FLASH;
            self->step = 10;
            ENTITY_RESET_PHASE(self);
            lifeLost = damage;
        }
        if ((hit & HIT_STRENGTH_RESULT) != 0) {
            data->turnSpeed = data->hitHeading;
            if ((hit & 0x4000000) != 0) {
                self->step = 11;
                ENTITY_RESET_PHASE(self);
                self->tint = ENTITY_TINT_FLASH;
            } else if ((hit & 0x2000000) != 0) {
                self->step = 12;
                ENTITY_RESET_PHASE(self);
                self->tint = ENTITY_TINT_FLASH;
            }
            lifeLost = damage;
        }
        if (AddEntityLife(self, -lifeLost) != 0 || data->hitsLeft <= 0) {
            self->step = 11;
            ENTITY_RESET_PHASE(self);
            return -1;
        }
    }
    return 0;
}

/* 0x800EADB4 */
uint32_t Horokko_FlyUntilWallHit(Actor *self, uint32_t heading)
{
    if ((HOROKKO_DATA(self)->contact & 4) != 0) {
        self->velocity.y = (short)(-(int)self->velocity.y >> 1);
        self->velocity.z = self->velocity.z >> 1;
        self->rotation.pitch = 0;
        self->airborne = 1;
        PlaySoundAt(SOUND_BOUNCE_OFF_FLOOR, &self->position.coordinates);
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, (int)self->velocity.y, (int)self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

/* 0x800EA44C */
void Horokko_MoveForwardUntilBlocked(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        self->phase = 1;
        self->animation = 1;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    if ((data->contact & (HOROKKO_CONTACT_WALL_X | HOROKKO_CONTACT_WALL_Z)) != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EACD0 */
void Horokko_FlyAfterThrow(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint32_t hitWall;
    if (((HOROKKO_DATA(self)->hit.flags & HIT_BODY) != 0) && (0 <= self->life)) {
        self->velocity.z = (short)(-(int)self->velocity.z >> 1);
        self->life = 65535;
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                 self->position.components.y.parts.units - 64, self->position.components.z.parts.units);
    }
    hitWall = Horokko_FlyUntilWallHit(self, (int)self->rotation.heading);
    if (hitWall != 0) {
        if (self->subPhase == 0) {
            self->subPhase++;
            self->animation = 2;
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
        } else {
            if (0 <= self->life) {
                ENTITY_START_STATE(self, 2);
            } else {
                ENTITY_START_STATE(self, 4);
            }
            self->velocity.y = 0;
            self->airborne = 0;
        }
    }
    Horokko_MoveWithCollision(self);
}

/* 0x800EA280 */
void Horokko_TurnToHeadingThenMove(Actor *self)
{
    int blockingSide;
    short angle;
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        data->turnSpeed = (signed char)self->spawn.settings.spawnSetting2;
        ENTITY_START_PHASE(self, 1);
        self->animation = 1;
    }
    if (self->rotation.heading != self->moveHeading) {
        if (ApproachMagnitude(&self->velocity.z, -16, 0) != 0) {
            self->velocity.z = 0;
            if ((unsigned)(TurnEntityToward((struct EntityBody *)self, self->moveHeading, 64) + 64) <= 128) {
                self->rotation.heading = self->moveHeading;
            }
        }
    } else {
        if (ApproachMagnitude(&self->velocity.z, -16, 576) != 0) {
            self->velocity.z = -576;
            self->subPhase = 0;
        }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    if (((self->position.components.x.parts.units >> 9) != (self->previousPosition.x.parts.units >> 9) ||
         (self->position.components.z.parts.units >> 9) != (self->previousPosition.z.parts.units >> 9)) &&
        --data->turnSpeed < 0) {
        self->subPhase = 1;
        self->moveHeading = (uint16_t)(self->moveHeading + ANGLE_180) & ANGLE_MASK;
        data->turnSpeed = (int32_t)((uint32_t)self->spawn.settings.spawnSetting2 << 24) >> 23;
        return;
    }
    if (self->subPhase == 0) {
        angle = self->moveHeading;
        if (angle & 0x400)
            blockingSide = 1;
        else
            blockingSide = 2;
        if ((data->contact & 3) == blockingSide) {
            self->subPhase = 1;
            self->velocity.z = 0;
            self->moveHeading = (self->moveHeading + ANGLE_180) & ANGLE_MASK;
            data->turnSpeed = (int32_t)((uint32_t)self->spawn.settings.spawnSetting2 << 24) >> 23;
        }
    }
}
