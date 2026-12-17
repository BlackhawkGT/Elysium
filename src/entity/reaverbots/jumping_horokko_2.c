#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "golbesh_horokko.h"
#include "horokko_contacts.h"
#include "jumping_horokko_callbacks.h"
#include "long_vector_views.h"
#include "mammoo.h"
#include "menu_data.h"
#include "mirumijee_matrix_battery.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "sound_names.h"
void Golbesh_FallAfterThrow();
void JumpingHorokko_StartJump();


/* 0x800E8080 */
void JumpingHorokko_WaitForFlagThenMove(Actor *self)
{
    int flagSet;
    if (self->phase == 0) {
        JumpingHorokko_StartJump(self);
        self->animation = 0;
        *(signed char *)&HOROKKO_DATA(self)->status = (signed char)0x84;
        ENTITY_START_PHASE(self, 1);
    }
    flagSet = IsGameFlagSet((int)self->spawn.values.spawnValue2);
    if (flagSet != 0) {
        self->step = 11;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E81D8 */
void JumpingHorokko_WaitForFlagThenStart(Actor *self)
{
    EntityStats *stats;
    int life;
    if (self->phase == 0) {
        JumpingHorokko_StartJump(self);
        *(signed char *)&HOROKKO_DATA(self)->status = (signed char)0x8f;
        self->animation = 0;
        ENTITY_START_PHASE(self, 1);
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    if (IsGameFlagSet(self->spawn.values.spawnValue2) != 0) {
        stats = g_entityStats[self->type];
        life = stats[self->statsRow].life;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        self->maxLife = life;
        self->life = life;
    }
}

/* 0x800E7B90 */
void JumpingHorokko_Init(Actor *self)
{
    HorokkoData *data;
    EntityStats *stats;
    int life;
    data = (HorokkoData *)&self->data;
    if (AttachEntityModelVariant(self, g_jumpingHorokkoModelVariants + self->statsRow) == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->animation = 4;
    self->previousAnimation = ANIMATION_NONE;
    self->flags |= ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    stats = g_entityStats[self->type];
    life = stats[self->statsRow].life;
    self->collisionShape = &g_jumpingHorokkoCollisionShape;
    self->extraCollisionShapes = g_jumpingHorokkoExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->hitsLeft = 3;
    data->mode = g_jumpingHorokkoStartModes[self->variant & 0xf];
    data->attackSignalData.attackSignal = FindAreaSignalForEntity(self, 0);
    switch (self->variant & 0xf) {
        case 0:
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting2 != 0)
                data->mode = 3;
            self->position.components.y.parts.units = GetEntityFloorHeight(self);
            break;
        case 2:
            self->pitchAcceleration = self->position.components.x.parts.units;
            self->turnAcceleration = self->position.components.z.parts.units;
            JumpingHorokko_StartJump(self);
            if ((signed char)self->spawn.settings.spawnSetting2 != 0)
                data->mode = 3;
            self->position.components.y.parts.units = GetEntityFloorHeight(self);
            break;
        case 3:
            self->moveHeading = self->rotation.heading;
            JumpingHorokko_StartJump(self);
            self->position.components.y.parts.units = GetEntityFloorHeight(self);
            break;
        case 4:
            if ((signed char)self->spawn.settings.spawnSetting2 != 0)
                data->mode = 3;
            break;
        case 5:
            self->life = 65535;
            if ((signed char)self->spawn.settings.spawnSetting2 != 0)
                data->mode = 3;
            break;
        case 6:
            self->animation = 0;
            break;
    }
    switch (self->statsRow) {
        case 0:
            break;
        case 3:
        case 5:
            Golbesh_SpawnAttachedFlame(self, 0, 140);
            Golbesh_SpawnAttachedFlame(self, 1, 64);
            Golbesh_SpawnAttachedFlame(self, 3, 64);
    }
    ENTITY_START_STATE(self, 1);
    self->step = g_jumpingHorokkoStartSteps[self->variant & 0xf];
    MarkEntityCell(self->index, 0);
}

/* 0x800E8890 */
void JumpingHorokko_Fall(Actor *self)
{
    int landed;
    HorokkoData *data = HOROKKO_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x4c;
            self->phase = 1;
            self->animation = 1;
            self->acceleration.y = 64;
            ResetScale(self);
        case 1:
            landed = Golbesh_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                /* In this stage file the shared helper reads the jumping Horokko's mode table. */
                SetStateFromVariantA(self);
            }
    }
}

/* 0x800E8E94 */
void JumpingHorokko_MoveUntilWall(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        self->phase = 1;
        self->animation = 1;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    if ((data->contact & (HOROKKO_CONTACT_WALL_X | HOROKKO_CONTACT_WALL_Z)) != 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E8278 */
void JumpingHorokko_StartCircling(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    JumpingHorokko_StartJump(self);
    data->status = 0;
    self->step = 4;
    ENTITY_RESET_PHASE(self);
}

/* 0x800E833C */
void JumpingHorokko_CirclePlayer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    Player *player = &PLAYER_DATA(&g_player)->player;
    short *speed;
    uint32_t result;
    uint32_t heading;
    int playerDistance;
    uint32_t signal;
    uint32_t playerHeading;
    uint32_t random;
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        self->animation = 1;
        ENTITY_START_PHASE(self, 1);
    }
    heading = GetCircleHeadingAroundPlayer(self, (uint16_t *)&data->turnDirectionData.turnDirection, 500, 700);
    speed = &self->velocity.z;
    if (ApproachMagnitude(speed, -16, 384) != 0) {
        *speed = -384;
    }
    TurnEntityToward((struct EntityBody *)self, heading, 32);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)(short)*speed);
    result = FindEntityInNearbyCells((EntityBody *)self, &data->turnDirectionData.turnDirection, 0);
    if (result != 0) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
    playerDistance = GetDistanceXZ(&player->position.coordinates, &self->position.coordinates);
    if (data->waitTimer != 0) {
        data->waitTimer--;
    }
    if (data->waitTimer == 0 && (random = NEXT_RANDOM2(), ((0x2c0 >> (random & 0xf)) & 1) != 0)) {
        if ((self->variant & 0x80) == 0) {
            if (playerDistance < 700 && (self->engineFlags & ENGINE_OUT_OF_VIEW) == 0) {
                signal = ReadAreaSignal((signed char)data->attackSignalData.attackSignal, 0);
                if ((signal & 1) == 0) {
                    RaiseAreaSignal((signed char)data->attackSignalData.attackSignal, 1);
                    self->step = 7;
                    ENTITY_RESET_PHASE(self);
                }
            }
        } else {
            playerHeading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            result = ShortestAngleDelta12((int)self->rotation.heading, (int)playerHeading);
            if (result + 384 < 768 && playerDistance < 1400 && (self->engineFlags & ENGINE_OUT_OF_VIEW) == 0) {
                signal = ReadAreaSignal((signed char)data->attackSignalData.attackSignal, 0);
                if ((signal & 1) == 0) {
                    RaiseAreaSignal((signed char)data->attackSignalData.attackSignal, 1);
                    self->step = 17;
                    ENTITY_RESET_PHASE(self);
                }
            }
        }
    }
    if (((data->mode == 3) && (result == 0)) &&
        ((random = NEXT_RANDOM2(), ((0x80 >> (random & 0xf)) & 1) != 0 && (1536 < playerDistance)))) {
        self->step = 8;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E8774 */
void Horokko_State2_Step3(Actor *self)
{
    HorokkoData *data;
    int turnDelta;
    short turnSpeed;
    uint32_t random;
    data = (HorokkoData *)&self->data;
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        data->status = 4;
        turnDelta = self->rotation.heading - self->previousRotation.heading;
        random = NEXT_RANDOM_SEED2(g_randomSeed);
        g_randomSeed = random;
        turnSpeed = g_jumpingHorokkoSpinSpeeds[random & 0xf];
        data->turnSpeed = turnSpeed;
        if (turnDelta != 0) {
            if (turnDelta < 0) {
                data->turnSpeed = -turnSpeed;
            }
        } else if ((data->turnDirectionData.turnDirection & 1) != 0) {
            data->turnSpeed = -turnSpeed;
        }
        self->velocity.z = -384;
        self->animation = 1;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    self->rotation.heading += data->turnSpeed;
    if ((data->contact & (HOROKKO_CONTACT_WALL_X | HOROKKO_CONTACT_WALL_Z)) == 0) {
        Horokko_SetStepFromMode(self);
    }
}

void JumpingHorokko_TurnAwayFromWall(Actor *self)
{
    HorokkoData *data;
    int turnDelta;
    short turnSpeed;
    uint32_t random;
    data = (HorokkoData *)&self->data;
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        data->status = 4;
        turnDelta = self->rotation.heading - self->previousRotation.heading;
        random = NEXT_RANDOM_SEED2(g_randomSeed);
        g_randomSeed = random;
        turnSpeed = g_jumpingHorokkoSpinSpeeds[random & 0xf];
        data->turnSpeed = turnSpeed;
        if (turnDelta != 0) {
            if (turnDelta < 0) {
                data->turnSpeed = -turnSpeed;
            }
        } else if ((data->turnDirectionData.turnDirection & 1) != 0) {
            data->turnSpeed = -turnSpeed;
        }
        self->velocity.z = -384;
        self->animation = 1;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    self->rotation.heading += data->turnSpeed;
    if ((data->contact & (HOROKKO_CONTACT_WALL_X | HOROKKO_CONTACT_WALL_Z)) == 0) {
        SetStateFromVariantA(self);
    }
}

/* 0x800E8F10 */
void JumpingHorokko_ReturnHome(Actor *self)
{
    int16_t *speed;
    int reached;
    uint32_t found;
    uint32_t heading;
    int distance;
    EntityPosition home;
    uint32_t random;
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        HOROKKO_DATA(self)->status = 4;
        self->animation = 1;
        ENTITY_START_PHASE(self, 1);
    }
    speed = &self->velocity.z;
    reached = ApproachMagnitude(speed, -16, 384);
    if (reached != 0) {
        *speed = -384;
    }
    home.x.value = (int)(short)self->pitchAcceleration << 16;
    home.z.value = (int)*(short *)&self->turnAcceleration << 16;
    heading = GetHeadingTo(&home, &self->position.coordinates);
    random = NEXT_RANDOM_SEED2(g_randomSeed);
    g_randomSeed = random;
    TurnEntityToward((struct EntityBody *)self, (uint32_t)heading, (int)g_jumpingHorokkoHomeTurnRates[random & 0xf]);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)(short)*speed);
    found = FindEntityInNearbyCells((EntityBody *)self, &HOROKKO_DATA(self)->turnDirectionData.turnDirection, 0);
    if (found != 0) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
    distance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
    if (distance < 700) {
        data->mode = 0;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E91E4 */
void JumpingHorokko_KnockedBack(Actor *self)
{
    uint8_t updatedFlags;
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        data->status = 6;
        self->animation = 2;
        self->rotation.heading = (uint16_t)data->turnSpeed;
        self->velocity.x = 0;
        self->velocity.z = -672;
        if (self->airborne != 0) {
            self->acceleration.y = 64;
        } else {
            self->velocity.y = 0;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ResetScale(self);
        data->extra.timer = 6;
        data->hitsLeft = 3;
        if (self->life < 0) {
            updatedFlags = data->status | HOROKKO_NO_FALL;
        } else {
            updatedFlags = data->status & ~HOROKKO_NO_FALL;
        }
        data->status = updatedFlags;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    if (self->life >= 0) {
        if (data->extra.timer != 0) {
            data->extra.timer--;
        }
        if ((data->extra.timer == 0) && (self->airborne == 0)) {
            SetStateFromVariantA(self);
            return;
        }
    } else {
        data->extra.timer--;
        if ((data->extra.timer == 0) || (self->airborne != 0)) {
            ENTITY_START_STATE(self, 3);
        }
    }
}

/* 0x800E9344 */
void JumpingHorokko_PushedBack(Actor *self)
{
    int landed;
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        *(volatile uint8_t *)&data->status = 2;
        ENTITY_START_PHASE(self, 1);
        self->animation = 0;
        self->velocity.x = 0;
        self->velocity.z = -384;
        self->acceleration.z = 64;
        if (self->airborne != 0) {
            self->acceleration.y = 64;
        } else {
            self->velocity.y = 0;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ResetScale(self);
    }
    if (self->airborne != 0) {
        landed = Golbesh_FallAndBounce(self, (int)data->turnSpeed);
        if (landed != 0) {
            self->airborne = 0;
            self->velocity.y = 0;
        }
    } else {
        MovePositionAtHeading(&self->position.coordinates, (int)data->turnSpeed, 0, (int)self->velocity.y,
                              (int)self->velocity.z);
    }
    self->velocity.z += self->acceleration.z;
    if (self->velocity.z >= 0) {
        self->velocity.z = 0;
    }
    if (self->velocity.z == 0 && self->airborne == 0) {
        SetStateFromVariantA(self);
    }
}

/* 0x800E7EEC */
void JumpingHorokko_Fight(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    EntityPosition *position;
    self->tint = ENTITY_TINT_NORMAL;
    Golbesh_ReadCollisionFlags(self);
    self->previousAnimation = self->animation;
    position = &self->position.coordinates;
    self->previousPosition = *position;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if ((data->status & HOROKKO_IGNORES_HITS) == 0) {
        JumpingHorokko_ApplyHitDamage(self);
    }
    g_jumpingHorokkoFightSteps[self->step](self);
    if (((signed char)self->animationEvents & 0x80) != 0) {
        PlaySoundAt(SOUND_HOROKKO_STEP, position);
    }
    if (Golbesh_MoveWithCollisionAndBody(self) != 0) {
        self->airborne = 1;
        if ((data->status & HOROKKO_NO_FALL) == 0) {
            self->step = 9;
            ENTITY_RESET_PHASE(self);
        }
    } else if ((data->contact & (HOROKKO_CONTACT_WALL_X | HOROKKO_CONTACT_WALL_Z)) != 0 &&
               (data->status & HOROKKO_IGNORES_WALLS) == 0) {
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
    if (self->life >= 0) {
        if (TryPlayerLiftEntity(self, 0) != 0) {
            ENTITY_START_STATE(self, 2);
            data->status |= HOROKKO_NO_HIT_SPHERE;
            self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
        }
    }
}

/* 0x800E9698 */
void JumpingHorokko_RunCarriedSteps(Actor *self)
{
    if (self->step != 0) {
        Golbesh_ReadCollisionFlags(self);
    }
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_jumpingHorokkoCarriedSteps[self->step](self);
}

/* 0x800E9748 */
void JumpingHorokko_Carried(Actor *self)
{
    uint32_t release;
    LongVector throwVelocity;
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        data->status = 0x41;
        self->phase = 1;
        self->animation = 5;
        ResetScale(self);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->status &= ~HOROKKO_NO_HIT_SPHERE;
        self->engineFlags = self->engineFlags & ~ENGINE_ALWAYS_IN_VIEW;
        data->turnSpeed = g_playerRotY;
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity, 0, -256, -896);
            self->velocity.x = 0;
            self->velocity.y = throwVelocity.y;
            self->velocity.z = throwVelocity.z;
            data->status |= HOROKKO_HURTS_ON_TOUCH;
        } else {
            self->velocity.y = -768;
            self->velocity.z = -64;
        }
        self->acceleration.y = 64;
        self->rotation.heading = data->turnSpeed;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Golbesh_FallAfterThrow(self);
    }
}

/* 0x801009C4 */
uint8_t g_jumpingHorokkoModelVariants[8] = {
    2, 1, 0, 4, 3, 5, 0, 0,
};

/* 0x801009D4 */
uint8_t g_jumpingHorokkoStartModes[8] = {
    0, 0, 2, 1, 0, 0, 4, 0,
};

/* 0x801009CC */
uint8_t g_jumpingHorokkoStartSteps[8] = {
    3, 0, 12, 10, 1, 2, 13, 0,
};

/* 0x80100948 */
CollisionShape g_jumpingHorokkoCollisionShape = {
    -32, 32, -160, 0, -32, 32,
};

/* 0x800F0B90 */
signed char g_jumpingHorokkoSpinSpeeds[16] = {
    64, 48, 96, 48, 96, 48, 64, 48, 64, 48, 96, 48, 96, 48, 64, 48,
};
