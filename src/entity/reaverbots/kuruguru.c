#include "actor_animation_status.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "camera_orbit.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "giwan_kuruguru.h"
#include "kuruguru_helpers.h"
#include "kuruguru_steps.h"
#include "life_and_energy.h"
#include "math_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "sera.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

/* 0x800ED9A8 */
void Kuruguru_Flinch(Actor *self)
{
    short timer;
    uint32_t landed;
    KuruguruData *data = KURUGURU_DATA(self);
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        data->status = 6;
        self->animation = 0;
        data->extra.timer = 2;
        self->velocity.z = 0;
        if (self->airborne != 0) {
            self->acceleration.y = 64;
        } else {
            self->velocity.y = 0;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ResetScale(self);
    }
    timer = data->extra.timer - 1;
    data->extra.timer = timer;
    if (timer == -1) {
        if (self->airborne == 0) {
            self->step = 5;
            ENTITY_RESET_PHASE(self);
        }
    }
    if (self->airborne == 0) {
        return;
    }
    landed = Kuruguru_FallAndBounce(self, (int)self->rotation.heading);
    if (landed != 0) {
        self->airborne = 0;
        self->velocity.y = 0;
    }
}

/* 0x800ECED0 */
void Kuruguru_HaltWithMotion0(Actor *self)
{
    self->animation = 0;
    ACTOR_DATA(self)->velocity.xy = 0;
    self->velocity.z = 0;
    self->acceleration.z = 0;
    ResetScale(self);
    self->engineFlags &= ~ENGINE_ALWAYS_IN_VIEW;
}

/* 0x800EE618 */
uint32_t Kuruguru_FallAndBounce(Actor *self, uint32_t heading)
{
    if ((KURUGURU_DATA(self)->contactData.contact & 4) != 0) {
        self->velocity.y = (short)(-(int)self->velocity.y >> 1);
        self->velocity.z >>= 1;
        self->airborne = 1;
        PlaySoundAt(SOUND_KURUGURU_BOUNCE, &self->position.coordinates);
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, (int)self->velocity.y, (int)self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

/* 0x800ED568 */
void Kuruguru_Charge(Actor *self)
{
    KuruguruData *data = KURUGURU_DATA(self);
    EntityPosition *position;
    if (self->phase == 0) {
        data->status = 0x26;
        self->animation = 2;
        ENTITY_START_PHASE(self, 1);
        ACTOR_DATA(self)->velocity.xy = 0;
        *(uint32_t *)&self->acceleration = 0;
        self->velocity.z = -384;
        data->extra.timer = 32;
    }
    if ((signed char)self->animationPose == 4 || (signed char)self->animationPose == 9) {
        PlaySoundAt(SOUND_KURUGURU_STEP, &self->position.coordinates);
    }
    if ((data->contactData.contact & (KURUGURU_CONTACT_WALL_X | KURUGURU_CONTACT_WALL_Z)) != 0) {
        position = &self->position.coordinates;
        PlaySoundAt(SOUND_KURUGURU_BOUNCE, position);
        StartCameraShakeAt(8192, 768, 256, 7168, position);
        StartVibrationFromPoint(0x501, 0x412c0, 256, 7168, position);
        self->step = 4;
        ENTITY_RESET_PHASE(self);
        data->status &= ~KURUGURU_ATTACKING;
    } else {
        MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    }
    self->velocity.z -= 32;
    if (self->velocity.z < -768) {
        self->velocity.z = -768;
    }
    data->extra.timer--;
    if (data->extra.timer == 0) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
        data->status &= ~KURUGURU_ATTACKING;
    }
}

/* 0x800ECC30 */
void Kuruguru_Init(Actor *self)
{
    int floorHeight;
    uint32_t result;
    int life;
    KuruguruData *data = KURUGURU_DATA(self);
    result = AttachEntityModelVariant(self, &self->statsRow);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    life = g_entityStats[self->type][self->statsRow].life;
    self->collisionShape = &g_kuruguruCollisionShape;
    self->extraCollisionShapes = g_kuruguruExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->armor = 0x43;
    data->flags = 0;
    data->hurt = 0;
    floorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = floorHeight;
    ENTITY_START_STATE(self, 1);
}

/* 0x800ED904 */
void Kuruguru_Fall(Actor *self)
{
    uint32_t landed;
    KuruguruData *data = KURUGURU_DATA(self);
    switch (self->phase) {
        case 0:
            *(volatile uint8_t *)&data->status = 0x4c;
            self->phase = 1;
            self->acceleration.y = 64;
            ResetScale(self);
            break;
        case 1:
            break;
        default:
            return;
    }
    landed = Kuruguru_FallAndBounce(self, (int)self->rotation.heading);
    if (landed != 0) {
        self->airborne = 0;
        *(volatile uint16_t *)&self->velocity.y = 0;
        if ((data->flags & KURUGURU_ROLLED_UP) == 0) {
            ENTITY_START_STATE(self, 1);
            return;
        }
        ENTITY_START_STATE(self, 0x801);
    }
}

/* 0x800ECD38 */
void Kuruguru_RunStep(Actor *self)
{
    int result;
    uint32_t lifted;
    KuruguruData *data = (KuruguruData *)&self->data;
    self->previousAnimation = self->animation;
    self->tint = ENTITY_TINT_NORMAL;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    result = Kuruguru_TakeDamage(self);
    if (result < 0) {
        Kuruguru_ExplodeAndDropPickups(self);
        return;
    }
    g_kuruguruSteps[(uint8_t)self->step](self);
    result = Kuruguru_MoveWithCollision(self);
    if (result != 0 && (data->status & KURUGURU_NO_FALL) == 0) {
        self->step = 11;
        ENTITY_RESET_PHASE(self);
    } else if ((data->contactData.contact & (KURUGURU_CONTACT_WALL_X | KURUGURU_CONTACT_WALL_Z)) != 0 &&
               (data->status & KURUGURU_IGNORES_WALLS) == 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    if (self->life >= 0) {
        lifted = TryPlayerLiftEntity(self, 0);
        if (lifted != 0) {
            ENTITY_START_STATE(self, 2);
            data->status |= KURUGURU_NO_HIT_SPHERE;
            self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
        }
    }
}

/* 0x800ECE90 */
void Kuruguru_Stop(Actor *self)
{
    KuruguruData *data = KURUGURU_DATA(self);
    Kuruguru_HaltWithMotion0(self);
    data->status = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800ED6E0 */
void Kuruguru_StayRolledUp(Actor *self)
{
    KuruguruData *data = KURUGURU_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        self->animation = 4;
        self->phase = 1;
        ACTOR_DATA(self)->velocity.xy = 0;
        *(uint32_t *)&self->acceleration = 0;
    }
}

/* 0x800EDC64 */
void Kuruguru_RunCarriedSteps(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_kuruguruCarriedSteps[self->step](self);
}

/* 0x800ED474 */
void Kuruguru_WindUpCharge(Actor *self)
{
    uint32_t playerHeading;
    KuruguruData *data = (KuruguruData *)&self->data;
    if (self->phase == 0) {
        data->status = 0;
        self->animation = 2;
        ENTITY_START_PHASE(self, 1);
        ACTOR_DATA(self)->velocity.xy = 0;
        *(uint32_t *)&self->acceleration = 0;
        self->velocity.z = 0;
        data->extra.timer = 16;
    }
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, (uint32_t)playerHeading, 128);
    self->scale.x = (data->extra.timer & 1) * 32 + 512;
    self->scale.y = 512 - (data->extra.timer & 1) * 32;
    self->scale.z = (data->extra.timer & 1) * 32 + 512;
    data->extra.timer--;
    if (data->extra.timer == 0) {
        self->step = 7;
        ENTITY_RESET_PHASE(self);
        ResetScale(self);
    }
}

/* 0x800ECF14 */
void Kuruguru_WaitForPlayer(Actor *self)
{
    KuruguruData *data = KURUGURU_DATA(self);
    int headingDiff;
    if (self->phase == 0) {
        data->status = 0;
        self->animation = 0;
        ACTOR_DATA(self)->velocity.xy = 0;
        *(uint32_t *)&self->acceleration = 0;
        self->phase = 1;
    }
    headingDiff = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    headingDiff = (self->rotation.heading & ANGLE_MASK) - (headingDiff & ANGLE_MASK);
    if ((uint32_t)(headingDiff + ANGLE_180) > ANGLE_360) {
        headingDiff = (-headingDiff ^ ANGLE_MASK) + 1;
    }
    if ((uint32_t)(headingDiff + ANGLE_90) < ANGLE_180) {
        if ((data->hit.flags & HIT_DAMAGE) != 0) {
            self->step = 4;
            ENTITY_RESET_PHASE(self);
            data->hurt |= KURUGURU_FLINCHED;
            return;
        }
        if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 1536) {
            self->step = 4;
            ENTITY_RESET_PHASE(self);
            data->hurt |= KURUGURU_FLINCHED;
            return;
        }
    }
    g_randomSeed = ((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
    if ((g_randomSeed & 0xff) == 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ED04C */
void Kuruguru_Wander(Actor *self)
{
    int absHeading;
    int playerHeading;
    int playerDistance;
    KuruguruData *data = KURUGURU_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        self->animation = 1;
        ACTOR_DATA(self)->velocity.xy = 0;
        *(uint32_t *)&self->acceleration = 0;
        self->velocity.z = -256;
        ENTITY_START_PHASE(self, 1);
        data->extra.timer = 32;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    if ((data->contactData.contact & (KURUGURU_CONTACT_WALL_X | KURUGURU_CONTACT_WALL_Z)) != 0) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        return;
    }
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    absHeading = (int)playerHeading;
    if (absHeading < 0) {
        absHeading = -absHeading;
    }
    if (absHeading < ANGLE_90) {
        playerDistance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
        if (playerDistance < 1536) {
            self->step = 4;
            ENTITY_RESET_PHASE(self);
            data->hurt |= KURUGURU_FLINCHED;
            return;
        }
    }
    data->extra.timer--;
    if (data->extra.timer == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ED2EC */
void Kuruguru_ChasePlayer(Actor *self)
{
    uint32_t angleToPlayer;
    uint32_t playerHeading;
    int playerDistance;
    KuruguruData *data = (KuruguruData *)&self->data;
    if (self->phase == 0) {
        data->status = 0;
        self->animation = 1;
        ENTITY_START_PHASE(self, 1);
        ACTOR_DATA(self)->velocity.xy = 0;
        *(uint32_t *)&self->acceleration = 0;
        self->velocity.z = -256;
        data->extra.timer = 90;
    }
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    angleToPlayer = (uint32_t)playerHeading;
    TurnEntityToward((struct EntityBody *)self, angleToPlayer, 64);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    playerDistance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
    if (playerDistance < 512) {
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    } else if (playerDistance > 2560) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        data->hurt &= ~KURUGURU_FLINCHED;
    } else {
        angleToPlayer = (self->rotation.heading & ANGLE_MASK) - (angleToPlayer & ANGLE_MASK);
    }
    if (ANGLE_360 < angleToPlayer + ANGLE_180) {
        angleToPlayer = (-angleToPlayer ^ ANGLE_MASK) + 1;
    }
    if (angleToPlayer + ANGLE_90 >= ANGLE_180) {
        data->extra.timer--;
        if (data->extra.timer == 0) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            data->hurt &= ~KURUGURU_FLINCHED;
            return;
        }
    } else {
        data->extra.timer = 90;
    }
}

/* 0x800ED714 */
void Kuruguru_HopAndRollUp(Actor *self)
{
    uint32_t landed;
    KuruguruData *data = KURUGURU_DATA(self);
    ShortVector *acceleration = (ShortVector *)&self->acceleration;
    if (self->phase == 0) {
        data->status = 6;
        self->velocity.z >>= 1;
        self->acceleration.z >>= 1;
        self->animation = 3;
        self->phase = 1;
        ACTOR_DATA(self)->velocity.xy = 0;
        *(uint32_t *)&acceleration->x = 0;
        if ((data->hurt & KURUGURU_HEAVY_HIT) != 0) {
            self->velocity.y = -768;
        } else {
            self->velocity.y = -576;
        }
        self->acceleration.y = 64;
        self->airborne = 1;
    }
    if ((signed char)self->airborne != 0) {
        landed = Kuruguru_FallAndBounce(self, 0);
        if (landed != 0) {
            self->airborne = 0;
            self->velocity.y = 0;
        }
    }
    if ((((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) && ((signed char)self->airborne == 0)) {
        self->animation = 4;
        self->step = 8;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ED80C */
void Kuruguru_HopAndUnroll(Actor *self)
{
    uint32_t landed;
    KuruguruData *data = KURUGURU_DATA(self);
    if (self->phase == 0) {
        *(volatile uint8_t *)&data->status = 6;
        self->animation = 5;
        self->velocity.z >>= 1;
        self->acceleration.z >>= 1;
        self->phase = 1;
        ACTOR_DATA(self)->velocity.xy = 0;
        *(volatile uint32_t *)&self->acceleration = 0;
        if ((data->hurt & KURUGURU_HEAVY_HIT) != 0) {
            self->velocity.y = -768;
        } else {
            self->velocity.y = -576;
        }
        self->acceleration.y = 64;
        self->airborne = 1;
    }
    if ((signed char)self->airborne != 0) {
        landed = Kuruguru_FallAndBounce(self, 0);
        if (landed != 0) {
            self->airborne = 0;
            self->velocity.y = 0;
        }
    }
    if ((((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) && ((signed char)self->airborne == 0)) {
        self->animation = 1;
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EDA94 */
void Kuruguru_KnockedBack(Actor *self)
{
    KuruguruData *data = KURUGURU_DATA(self);
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        data->status = 6;
        self->animation = 0;
        self->rotation.heading = data->moveHeading;
        self->velocity.x = 0;
        self->velocity.z = -320;
        if ((signed char)self->airborne != 0) {
            self->acceleration.y = 64;
        } else {
            self->velocity.y = 0;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ResetScale(self);
        data->extra.timer = 6;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    if ((((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) && ((signed char)self->airborne == 0)) {
        if (data->extra.timer != 0) {
            data->extra.timer--;
        }
        if ((data->extra.timer == 0) && ((signed char)self->airborne == 0)) {
            self->step = 5;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800EDB98 */
void Kuruguru_SlideBack(Actor *self)
{
    KuruguruData *data = KURUGURU_DATA(self);
    switch (self->phase) {
        case 0:
            *(volatile uint8_t *)&data->status = 2;
            ENTITY_START_PHASE(self, 1);
            self->animation = 0;
            self->velocity.x = 0;
            self->velocity.z = -384;
            self->acceleration.z = 64;
            if ((signed char)self->airborne != 0) {
                self->acceleration.y = 64;
            } else {
                self->velocity.y = 0;
            }
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            ResetScale(self);
            break;
    }
    MovePositionAtHeading(&self->position.coordinates, (int)data->moveHeading, 0, (int)self->velocity.y,
                          (int)self->velocity.z);
    self->velocity.z += self->acceleration.z;
    if (0 <= self->velocity.z) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ED1F0 */
void Kuruguru_HopBack(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];

    uint32_t playerHeading;
    KuruguruData *data = KURUGURU_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        self->animation = 2;
        ENTITY_START_PHASE(self, 1);
        *(uint32_t *)&self->velocity = 0;
        *(uint32_t *)&self->acceleration = 0;
        self->velocity.z = 384;
        data->extra.timer = 10;
        data->moveHeading = self->rotation.heading;
    }
    if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
        PlaySoundAt(SOUND_KURUGURU_STEP, &self->position.coordinates);
    }
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, (uint32_t)playerHeading, 128);
    MovePositionAtHeading(&self->position.coordinates, (int)data->moveHeading, 0, 0, (int)self->velocity.z);
    data->extra.timer--;
    if (data->extra.timer == 0) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x801079D4 */
CollisionShape g_kuruguruCollisionShape = { -80, 80, -80, 0, -80, 80 };

/* 0x800EE6B0 */
void Kuruguru_ExplodeAndDropPickups(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    short timer;
    Model *explosion;
    EntityStats *stats;
    uint8_t spawnFlags;
    KuruguruData *data = KURUGURU_DATA(self);
    self->tint = ENTITY_TINT_FLASH;
    if (self->phase == 0) {
        self->phase = 1;
        if ((signed char)self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        }
        self->acceleration.y = 64;
        data->extra.timer = 20;
        CountEnemyDefeat();
        explosion = CreateCommonModel();
        if (explosion != 0) {
            spawnFlags = explosion->spawnFlags;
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
    }
    if ((data->extra.timer & 1) != 0) {
        self->tint = 0x4214;
    }
    if (data->extra.timer < 5) {
        data->status |= KURUGURU_NO_LOCK_ON;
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
    Kuruguru_MoveWithCollision(self);
    if (((signed char)self->wasAirborne != 0) && ((signed char)self->airborne == 0)) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x800ECA40 */
void UpdateKuruguru(Actor *self)
{
    KuruguruData *data;
    int hitState;
    PartPosition *bodyPosition;
    uint32_t noLockOn;
    uint32_t hitKind;
    uint32_t damage;
    EntityStats *stats;
    data = (KuruguruData *)&self->data;
    g_kuruguruStates[self->state](self);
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
        if ((hitState & KURUGURU_NO_HIT_SPHERE) == 0) {
            noLockOn = ((hitState & KURUGURU_NO_LOCK_ON) != 0) << 19;
            if (self->state != 3) {
                if ((hitState & KURUGURU_HURTS_ON_TOUCH) == 0) {
                    hitKind = HIT_ATTACK | HIT_KNOCKDOWN;
                    if ((hitState & KURUGURU_ATTACKING) == 0) {
                        damage = stats->contactDamage;
                        hitKind = HIT_BODY;
                        if ((data->flags & KURUGURU_ROLLED_UP) == 0) {
                            hitKind = HIT_KNOCKDOWN | HIT_BODY;
                        }
                    } else {
                        damage = stats->attackDamage;
                    }
                    AddHitSphere(&bodyPosition->x, &data->hit,
                                 ((uint32_t)self->index << 24) | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                                     (HIT_RECORD_ATTACKER_DIRECTION | 0x16),
                                 hitKind | damage);
                } else {
                    AddHitSphere(&bodyPosition->x, &data->hit,
                                 (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x200016),
                                 stats->stunDamage | HIT_FROM_PLAYER);
                }
            } else {
                AddHitSphere(&bodyPosition->x, &data->hit,
                             ((uint32_t)self->index << 24) | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                                 (HIT_RECORD_ATTACKER_DIRECTION | 0x14),
                             HIT_TOUCH);
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            self->position.components.y.parts.units -= 24;
            AddShadow((struct EntityBody *)self, 128, 256, 0);
            self->position.components.y.parts.units += 24;
        }
    }
}

/* 0x800EDEC0 */
void Kuruguru_TumbleAfterThrow(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    signed char bouncesLeft;
    short spinSpeed;
    short spinAcceleration;
    uint32_t headingChange;
    short pitch;
    KuruguruData *data = KURUGURU_DATA(self);

    if ((data->hit.flags & HIT_BODY) != 0 && self->life >= 0) {
        data->flags |= 8;
        self->pitchSpeed *= -1;
        *(short *)&self->pitchAcceleration *= -1;
        self->velocity.z *= -1;
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                 self->position.components.y.parts.units - 64, self->position.components.z.parts.units);
        data->status |= KURUGURU_NO_HIT_SPHERE;
    }
    ACCELERATE_SPIN(self->rotation.pitch, self->pitchSpeed, self->pitchAcceleration);
    if (Kuruguru_FallAndBounce(self, self->rotation.heading) != 0) {
        bouncesLeft = self->spawn.settings.spawnSetting - 1;
        self->spawn.settings.spawnSetting = bouncesLeft;
        if (bouncesLeft != 0) {
            if ((NEXT_RANDOM2() & 3) != 0) {
                *(short *)&self->pitchAcceleration >>= 1;
                self->pitchSpeed >>= 1;
            }
        } else {
            if (self->life >= 0) {
                spinSpeed = ABS(*(rcossin_tbl + (self->rotation.pitch & ANGLE_MASK) * 2 + 1) >> 5) + 2;
                spinAcceleration = spinSpeed;
                if (spinAcceleration > 32) {
                    spinAcceleration = 32;
                }
                pitch = self->rotation.pitch & ANGLE_MASK;
                if (pitch < ANGLE_90) {
                    data->flags |= 2;
                    self->pitchSpeed = -spinSpeed;
                    self->pitchAcceleration = -spinAcceleration;
                } else if (pitch < ANGLE_180) {
                    data->flags &= ~2;
                    self->pitchSpeed = spinSpeed;
                    self->pitchAcceleration = spinAcceleration;
                } else if (pitch < ANGLE_270) {
                    data->flags &= ~2;
                    self->pitchSpeed = -spinSpeed;
                    self->pitchAcceleration = -spinAcceleration;
                } else {
                    data->flags |= 2;
                    self->pitchSpeed = spinSpeed;
                    self->pitchAcceleration = spinAcceleration;
                }
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            } else {
                ENTITY_START_STATE(self, 3);
            }
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->velocity.z = 0;
            self->airborne = 0;
        }
    }
    Kuruguru_MoveWithCollision(self);
    if ((data->contactData.contact & KURUGURU_HIT_FLOOR_OR_CEILING) != 0) {
        self->velocity.y = 0;
        self->rotation.pitch = (ANGLE_360 - self->rotation.pitch) & ANGLE_MASK;
    }
    if ((data->contactData.contact & (KURUGURU_CONTACT_WALL_X | KURUGURU_CONTACT_WALL_Z)) != 0) {
        headingChange = (self->rotation.heading & ANGLE_MASK) - (self->previousRotation.heading & ANGLE_MASK);
        if (headingChange + ANGLE_180 > ANGLE_360) {
            headingChange = (-headingChange ^ ANGLE_MASK) + 1;
        }
        if (headingChange + ANGLE_90 >= ANGLE_180) {
            data->flags ^= 4;
            self->pitchSpeed *= -1;
            *(short *)&self->pitchAcceleration *= -1;
            self->rotation.heading += ANGLE_180;
            self->velocity.z *= -1;
        }
    }
}

/* 0x800EE1D4 */
void Kuruguru_RollOntoFeet(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    signed char landingResult = 0;
    int spinSpeed;
    short dy;
    short dx;
    short rollZ;
    short rollY;
    short pivotZ;
    short pivotY;
    KuruguruData *data = KURUGURU_DATA(self);
    if (self->phase == 0) {
        data->status = 0x19;
        self->phase = 1;
        self->airborne = 1;
    }
    if ((signed char)g_playerUnderwater != 1) {
        spinSpeed = abs(((int16_t(*)[2])rcossin_tbl)[self->rotation.pitch & ANGLE_MASK][1] >> 5);
        if (spinSpeed < 64) {
            spinSpeed = 64;
        }
        if (spinSpeed > 255) {
            spinSpeed = 255;
        }
    } else {
        spinSpeed = abs(((int16_t(*)[2])rcossin_tbl)[self->rotation.pitch & ANGLE_MASK][1] >> 6);
        if (spinSpeed < 8) {
            spinSpeed = 8;
        }
        if (spinSpeed > 32) {
            spinSpeed = 32;
        }
    }
    if ((short)self->pitchAcceleration < 0) {
        self->pitchAcceleration = -spinSpeed;
    } else {
        self->pitchAcceleration = spinSpeed;
    }
    self->pitchSpeed = self->pitchAcceleration;
    self->rotation.pitch += self->pitchSpeed;
    dx = ((int16_t(*)[2])rcossin_tbl)[self->rotation.pitch & ANGLE_MASK][0] -
         ((int16_t(*)[2])rcossin_tbl)[self->previousRotation.pitch & ANGLE_MASK][0];
    dy = ((int16_t(*)[2])rcossin_tbl)[self->rotation.pitch & ANGLE_MASK][1] -
         ((int16_t(*)[2])rcossin_tbl)[self->previousRotation.pitch & ANGLE_MASK][1];
    rollY = (dx * 80) >> 8;
    rollZ = (dy * -80) >> 8;
    if (data->flags & 2) {
        pivotY = (dy * 24) >> 8;
        pivotZ = (dx * -24) >> 8;
        if (self->pitchSpeed > 0) {
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, rollY + pivotY,
                                  rollZ - pivotZ);
            if ((self->rotation.pitch & ANGLE_MASK) < ANGLE_180)
                landingResult = 2;
        } else {
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, pivotY - rollY,
                                  -rollZ - pivotZ);
            if ((self->rotation.pitch & ANGLE_MASK) > ANGLE_180)
                landingResult = 2;
        }
        if (landingResult != 0) {
            self->rotation.pitch = 0;
            self->animation = 4;
            self->rotation.heading += ANGLE_180;
            if (landingResult == 1)
                self->position.components.y.parts.units = data->floorHeightData.floorHeightLow;
            else
                self->position.components.y.parts.units -= 24;
            self->airborne = 0;
            ENTITY_START_STATE(self, 0x801);
            if ((data->flags |= KURUGURU_ROLLED_UP) & 8) {
                self->life = -1;
                ENTITY_START_STATE(self, 3);
            }
        }
    } else {
        pivotY = (dy * 104) >> 8;
        pivotZ = (dx * -104) >> 8;
        if (self->pitchSpeed > 0) {
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, pivotY - rollY,
                                  -rollZ - pivotZ);
            if ((self->rotation.pitch & ANGLE_MASK) > ANGLE_180)
                landingResult = 2;
        } else {
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, rollY + pivotY,
                                  rollZ - pivotZ);
            if ((self->rotation.pitch & ANGLE_MASK) < ANGLE_180)
                landingResult = 2;
        }
        if (landingResult != 0) {
            self->rotation.pitch = 0;
            self->animation = 0;
            self->rotation.heading += ANGLE_180;
            if (landingResult == 1)
                self->position.components.y.parts.units = data->floorHeightData.floorHeightLow;
            else
                self->position.components.y.parts.units += 104;
            self->airborne = 0;
            ENTITY_START_STATE(self, 0x501);
            if ((data->flags &= ~KURUGURU_ROLLED_UP) & 8) {
                self->life = -1;
                ENTITY_START_STATE(self, 3);
            }
        }
    }
    self->position.components.y.parts.units -= 24;
    Kuruguru_MoveWithCollision(self);
    self->position.components.y.parts.units += 24;
}

/* 0x800EE948 */
int Kuruguru_TakeDamage(Actor *self)
{
    uint32_t hit;
    uint32_t damage;
    uint32_t damageTaken;
    KuruguruData *data = KURUGURU_DATA(self);
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        if ((data->status & KURUGURU_ATTACKING) != 0) {
            if ((hit & HIT_HEAVY) == 0) {
                return 0;
            }
            data->status &= ~KURUGURU_ATTACKING;
        } else if ((data->status & KURUGURU_IGNORES_DAMAGE) != 0) {
            return 0;
        }
        if ((data->flags & KURUGURU_ROLLED_UP) != 0) {
            data->moveHeading = data->hitHeading;
            self->tint = ENTITY_TINT_FLASH;
            if (AddEntityLife(self, -damage) != 0) {
                ENTITY_START_STATE(self, 3);
                return -1;
            }
            data->armor -= damage;
            if (data->armor > 0 && (hit & HIT_HEAVY) == 0) {
                return 0;
            }
            self->step = 10;
            ENTITY_RESET_PHASE(self);
            data->flags &= ~KURUGURU_ROLLED_UP;
            data->armor = 0x43;
            if ((hit & HIT_HEAVY) != 0) {
                data->hurt |= KURUGURU_HEAVY_HIT;
            } else {
                data->hurt &= ~KURUGURU_HEAVY_HIT;
            }
        } else {
            damageTaken = 0;
            if ((data->hurt & KURUGURU_FLINCHED) != 0) {
                if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
                    data->moveHeading = data->hitHeading;
                    self->tint = ENTITY_TINT_FLASH;
                    self->step = 12;
                    ENTITY_RESET_PHASE(self);
                    damageTaken = damage;
                }
                if ((hit & HIT_STRENGTH_RESULT) != 0) {
                    data->moveHeading = data->hitHeading;
                    self->tint = ENTITY_TINT_FLASH;
                    if ((hit & 0x4000000) != 0) {
                        self->step = 13;
                        ENTITY_RESET_PHASE(self);
                    } else if ((hit & 0x2000000) != 0) {
                        self->step = 14;
                        ENTITY_RESET_PHASE(self);
                    }
                    damageTaken = damage;
                }
            } else {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                data->hurt |= KURUGURU_FLINCHED;
                damageTaken = damage;
            }
            data->armor -= damageTaken;
            if (data->armor > 0 && (hit & HIT_HEAVY) == 0) {
                return 0;
            }
            self->step = 9;
            ENTITY_RESET_PHASE(self);
            data->flags |= KURUGURU_ROLLED_UP;
            data->armor = 0x43;
            if ((hit & HIT_HEAVY) != 0) {
                data->hurt |= KURUGURU_HEAVY_HIT;
            } else {
                data->hurt &= ~KURUGURU_HEAVY_HIT;
            }
        }
    }
    return 0;
}

/* 0x800EB70C */
int Kuruguru_MoveWithCollision(Actor *self)
{
    KuruguruData *data = KURUGURU_DATA(self);
    uint32_t collision;
    int floorHeight;
    uint32_t value;
    short sineOffset;
    short cosineOffset;
    data->contactData.contact = 0;
    if (TestEntityMapCollision(self) < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contactData.contact |= KURUGURU_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contactData.contact |= KURUGURU_CONTACT_WALL_Z;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            data->contactData.contact |= KURUGURU_HIT_FLOOR_OR_CEILING;
        }
        if ((data->status & KURUGURU_BOUNCES) != 0) {
            if (ReflectAnglesOnCollision(&self->rotation, collision) != 0) {
                data->contactData.contact |= KURUGURU_LANDED;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->contactData.contact |= KURUGURU_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contactData.contact |= KURUGURU_CONTACT_WALL_Z;
            }
        }
    }
    floorHeight = GetEntityFloorHeight(self);
    data->floorHeightData.floorHeight = floorHeight;
    if ((signed char)self->airborne == 0) {
        if (floorHeight - self->position.components.y.parts.units > 16) {
            data->contactData.contact |= KURUGURU_OFF_LEDGE;
            return 1;
        }
        self->position.components.y.parts.units = data->floorHeightData.floorHeightLow;
    } else if ((data->status & KURUGURU_BOUNCES) == 0) {
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            self->airborne = 0;
            self->position.components.y.parts.units = data->floorHeightData.floorHeightLow;
            data->contactData.contact |= KURUGURU_LANDED;
        }
    } else {
        value = rcossin_tbl[(self->rotation.pitch & ANGLE_MASK) * 2] * 80;
        sineOffset = ((int)value < 0 ? -value : value) >> 12;
        if ((uint16_t)((self->rotation.pitch & ANGLE_MASK) - ANGLE_90) < ANGLE_180) {
            value = COS_AT((self->rotation.pitch & ANGLE_MASK) * 4) * 104;
            cosineOffset = ((int)value < 0 ? -value : value) >> 12;
        } else {
            value = COS_AT((self->rotation.pitch & ANGLE_MASK) * 4) * 24;
            cosineOffset = ((int)value < 0 ? value : -value) >> 12;
        }
        if (data->floorHeightData.floorHeight < self->position.components.y.parts.units + sineOffset + cosineOffset) {
            self->position.components.y.parts.units = data->floorHeightData.floorHeightLow - sineOffset - cosineOffset;
            data->contactData.contact |= KURUGURU_LANDED;
        }
    }
    return 0;
}

/* 0x800EDCF4 */
void Kuruguru_Held(Actor *self)
{
    int release;
    LongVector throwVelocity;
    KuruguruData *data = KURUGURU_DATA(self);
    if (self->phase == 0) {
        self->tint = ENTITY_TINT_NORMAL;
        data->status = 0x41;
        self->phase = 1;
        self->animation = 6;
        ResetScale(self);
        data->flags = 0;
        self->rotation.pitch = 0;
        if ((signed char)g_player.underwater != 1) {
            self->spawn.settings.spawnSetting = 3;
        } else {
            self->spawn.settings.spawnSetting = 1;
        }
    }
    PlaceLiftedEntity((EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->status &= ~KURUGURU_NO_HIT_SPHERE;
        self->engineFlags &= ~ENGINE_ALWAYS_IN_VIEW;
        data->moveHeading = g_player.rotation.heading;
        if (release == 1) {
            if ((signed char)g_player.underwater != 1) {
                BuildOrientationFromVector(&throwVelocity, 0, -512, -640);
            } else {
                BuildOrientationFromVector(&throwVelocity, 0, -256, -320);
            }
            self->velocity.x = 0;
            self->velocity.y = (short)throwVelocity.y;
            self->velocity.z = (short)throwVelocity.z;
            data->status |= KURUGURU_HURTS_ON_TOUCH;
        } else if ((signed char)g_player.underwater != 1) {
            self->velocity.y = -768;
            self->velocity.z = -64;
        } else {
            self->velocity.y = -384;
            self->velocity.z = -32;
        }
        if ((signed char)g_player.underwater != 1) {
            self->acceleration.y = 64;
            self->pitchSpeed = 112;
        } else {
            self->acceleration.y = 32;
            self->pitchSpeed = 56;
        }
        self->rotation.heading = data->moveHeading;
        self->pitchAcceleration = 0;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Kuruguru_TumbleAfterThrow(self);
    }
}

/* 0x800ED170 */
void Kuruguru_TurnAround(Actor *self)
{
    int turnLeft;
    KuruguruData *data = KURUGURU_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        self->animation = 2;
        ENTITY_START_PHASE(self, 1);
        *(uint32_t *)&self->velocity = 0;
        *(uint32_t *)&self->acceleration = 0;
        data->moveHeading = self->rotation.heading + ANGLE_180 & ANGLE_MASK;
    }
    turnLeft = TurnEntityToward((struct EntityBody *)self, (int)data->moveHeading, 128);
    if (turnLeft == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EEE78 */
uint32_t Kuruguru_SetWallAndFloorHitFlags(Actor *self)
{
    uint32_t collision;
    KuruguruData *data = KURUGURU_DATA(self);
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & ENTITY_CONTACT_Z) != 0) {
            data->contactData.contact |= KURUGURU_CONTACT_WALL_X;
        }
        if ((collision & ENTITY_CONTACT_X) != 0) {
            data->contactData.contact |= KURUGURU_CONTACT_WALL_Z;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            data->contactData.contact |= KURUGURU_LANDED;
        }
    }
    return 0;
}
