#include "bonne_drache_kimotoma_states.h"
#include "bonne_drache_hover.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "machine_functions.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "bonne_drache_state_calls.h"
#include "entity_allocators.h"
#include "life_and_energy.h"
#include "reaverbot_functions.h"


/* 0x800F50FC */
void ApplyBonneDracheTurnSpeed(Model *self, int maxTurnSpeed)
{
    short turnSpeed;
    self->rotation.heading += (self->turnSpeed >> 4);
    {
        short currentSpeed = self->turnSpeed;
        turnSpeed = currentSpeed + self->turnAcceleration;
    }
    self->turnSpeed = turnSpeed;
    if (turnSpeed > maxTurnSpeed) {
        self->turnSpeed = (short)maxTurnSpeed;
    }
    if ((int)self->turnSpeed < -maxTurnSpeed) {
        self->turnSpeed = -(short)maxTurnSpeed;
    }
}

/* 0x800F0624 */
void BonneDrache_SaulKada_ClimbAway(Model *self)
{
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    uint32_t random;
    short unusedA;
    short unusedB;
    int heightAboveTarget;
    if (self->phase == 0) {
        data->statusData.bytes.status = 0x60;
        ResetBonneDracheMotion(self);
        data->flags |= BONNE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.y = -16;
        self->acceleration.z = -16;
        self->velocity.z = 0;
        random = NEXT_RANDOM2();
        self->rotation.roll = (random & 0x3f) - 32;
        data->climb = -48;
        ENTITY_START_PHASE(self, 1);
        self->targetZData.targetY = self->position.components.y.parts.units - 800;
    }
    heightAboveTarget = self->position.components.y.parts.units - self->targetZData.targetY;
    if (heightAboveTarget > ComputeFixedPointProjectionTerm((int)self->velocity.y, -(int)self->acceleration.y) >> 16) {
        if (ApproachVerticalSpeed(self, 768) != 0) {
            self->velocity.y = -768;
        }
    } else {
        if (ApproachVerticalSpeed(self, 0) != 0) {
            self->velocity.y = 0;
        }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
    if (self->velocity.y == 0) {
        self->step = 16;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EF1D8 */
void BonneDrache_SaulKada_Init(Model *self)
{
    uint32_t result;
    int life;
    EntityStats *stats;
    BonneDracheData *data;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveModel(self);
        return;
    }
    data = BONNE_DRACHE_DATA(self);
    stats = g_entityVariantStats[self->type];
    life = stats[self->variant & 0xf].life;
    self->collisionShape = &g_bonneDracheSaulKadaCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
    self->step = g_bonneDracheSaulKadaFirstSteps[self->variant & 0xf][(signed char)self->spawn.settings.spawnSetting];
    if ((self->variant & 0x80) != 0) {
        self->position.components.y.value = (uint32_t)self->position.components.y.value - 0xe000000U;
    }
}

/* 0x800EFE0C */
void BonneDrache_SaulKada_FlyInFrontOrBehindPlayer(Model *self)
{
    EntityPosition *position;
    int distanceFromPlayer;
    int brakingDistance;
    LongVector toTarget;
    EntityPosition target;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    Player *player = &g_player;
    if (self->phase == 0) {
        data->statusData.bytes.status = 0x70;
        data->flags = (data->flags | 1) & ~BONNE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.z = -24;
        ENTITY_START_PHASE(self, 1);
    }
    distanceFromPlayer = -22400;
    if ((data->flags & 8) != 0) {
        distanceFromPlayer = 22400;
    }
    RotateVectorY(&toTarget, player->rotation.heading, 0, 0, distanceFromPlayer);
    position = &self->position.coordinates;
    target.x.value = player->position.components.x.value + toTarget.x;
    target.y.value = player->position.components.y.value + toTarget.y;
    target.z.value = player->position.components.z.value + toTarget.z;
    GetHeadingTo(&target, position);
    brakingDistance = ComputeFixedPointProjectionTerm(self->velocity.z, -self->acceleration.z) >> 16;
    distanceFromPlayer = GetDistanceXZ(&target, position) + 64;
    if (distanceFromPlayer > brakingDistance && (signed char)data->counter != 0) {
        if (ApproachMagnitude(&self->velocity.z, self->acceleration.z, 1152) != 0) {
            self->velocity.z = -1152;
        }
    } else {
        if (ApproachMagnitude(&self->velocity.z, self->acceleration.z, 0) != 0) {
            self->velocity.z = 0;
        }
    }
    BonneDrache_SaulKada_HoverAbovePlayer(self);
    TurnBonneDracheTowardPoint(self, &target, 512, 24);
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    if (self->velocity.z == 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
        data->flags &= ~3;
    }
    if ((data->statusData.bytes.moveFlags & 2) != 0) {
        self->step = 14;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F1930 */
/* The final speed wraps to a signed 16-bit velocity. */
int BonneDrache_KeepDistanceFromPlayer(Model *self, int speed)
{
    short *forwardSpeed;
    int brakingDistance;
    int distance;
    short finalSpeed;
    uint8_t result;
    Player *player = &g_player;
    result = 0;
    brakingDistance = ComputeFixedPointProjectionTerm(self->velocity.z, -self->acceleration.z) >> 16;
    if (self->acceleration.z > result) {
        distance = -GetDistanceXZ(&player->position.coordinates, &self->position.coordinates);
        brakingDistance -= 1400;
    } else {
        distance = GetDistanceXZ(&player->position.coordinates, &self->position.coordinates);
        brakingDistance += 1400;
    }
    forwardSpeed = &self->velocity.z;
    if (distance > brakingDistance) {
        if (ApproachMagnitude(forwardSpeed, self->acceleration.z, speed) != 0) {
            finalSpeed = speed;
            if (self->acceleration.z <= 0) {
                finalSpeed = -finalSpeed;
            }
            *forwardSpeed = (short)finalSpeed;
        }
    } else {
        if (ApproachMagnitude(forwardSpeed, self->acceleration.z, 0) != 0) {
            *forwardSpeed = 0;
            result = 1;
        }
    }
    return result;
}

/* 0x800F1688 */
void BonneDrache_SaulKada_TurnTowardPlayer(Model *self, uint32_t maxTurnSpeed, int turnAcceleration)
{
    TurnBonneDracheTowardPoint(self, &g_player.position.coordinates, maxTurnSpeed, turnAcceleration);
}

/* 0x800F1B48 */
int BonneDrache_OscillateAroundHoverHeight(Model *self, int speed)
{
    int delta = self->moveHeading - 800;
    delta = self->position.components.y.parts.units - delta;
    return OscillateBonneDracheSpeed(self, speed, delta);
}

/* 0x800EFD38 */
void BonneDrache_SaulKada_HoverAtHeight(Model *self)
{
    int result;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    if ((data->flags & 4) == 0) {
        int lowerHeight;
        int heightError;
        lowerHeight = self->moveHeading - 800;
        heightError = self->position.components.y.parts.units - lowerHeight;
        if (heightError > 100) {
            self->acceleration.y = -16;
            data->flags |= 4;
        }
        if (heightError < -100) {
            self->acceleration.y = 16;
            data->flags |= 4;
            return;
        }
    } else {
        result = BonneDrache_OscillateAroundHoverHeight(self, 512);
        if (result != 0) {
            data->climb = 48;
            data->flags &= ~4;
            if (self->acceleration.y > 0) {
                self->acceleration.y = -8;
            } else {
                self->acceleration.y = 8;
            }
        }
    }
}

/* 0x800F0EF0 */
void BonneDrache_SaulKada_SpinAndCrash(Model *self)
{
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    EntityStats **statsTable;
    EntityStats *stats;
    Actor *spawnedActor;
    Model *spawnedModel;
    EntityPosition *position;
    int collision;
    uint8_t *flags;
    switch (self->step) {
        case 0:
            CountEnemyDefeat();
            if (self->turnSpeed > 0) {
                self->turnAcceleration = 128;
            } else {
                *(int16_t *)&self->turnAcceleration = -128;
            }
            if (self->rotation.roll > 0) {
                self->pitchSpeed = 64;
            } else {
                *(int16_t *)&self->pitchSpeed = -64;
            }
            self->velocity.y = 0;
            self->targetZData.flightHeading = self->rotation.heading;
            self->acceleration.y = 4;
            data->legTimer = 0;
            self->step = 1;
            flags = &data->flags;
            *flags &= ~BONNE_DRACHE_NO_WALL_COLLISION;
        case 1:
            self->velocity.y += self->acceleration.y;
            if (self->velocity.y < 512) {
                self->velocity.y = 512;
            }
            self->turnSpeed += self->turnAcceleration;
            self->rotation.heading += self->turnSpeed >> 4;
            if (self->turnSpeed > 2048) {
                self->turnSpeed = 2048;
            }
            if (self->turnSpeed < -2048) {
                self->turnSpeed = -2048;
            }
            if ((uint16_t)(self->rotation.roll + ANGLE_45) < ANGLE_90) {
                self->rotation.roll += self->pitchSpeed;
            }
            position = &self->position.coordinates;
            MovePositionAtHeading(position, self->targetZData.flightHeading, 0, self->velocity.y, self->velocity.z);
            collision = TestEntityMapCollision((EntityBody *)self);
            if (collision < 0) {
                QueueMapPieceHit(collision, 0xff);
                collision = MoveEntityWithMapCollision((struct EntityBody *)self);
                if (collision < 0) {
                    *position = self->previousPosition;
                }
                if ((collision & COLLISION_WALL) != 0) {
                    self->velocity.z = 0;
                }
                if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
                    self->velocity.y = 0;
                }
                if ((uint16_t)(self->rotation.roll + 256) > ANGLE_45) {
                    self->step = 2;
                }
            }
            break;
        case 2:
            spawnedModel = CreateCommonModel();
            if (spawnedModel != 0) {
                spawnedModel->flags = 1;
                spawnedModel->type = 7;
                spawnedModel->spawnFlags |= 2;
                spawnedModel->variant = 0;
                spawnedModel->position = self->position;
                spawnedModel->spawn.values.spawnValue = 0xc0;
                spawnedModel->spawn.values.spawnValue2 = 4;
            }
            spawnedActor = CreateActor();
            if (spawnedActor != 0) {
                spawnedActor->flags = 1;
                spawnedActor->type = 0xb;
                spawnedActor->subtype = 0;
                spawnedActor->variant = 0x80;
                spawnedActor->spawnFlags |= 2;
                spawnedActor->position.components.x.value = self->position.components.x.value;
                spawnedActor->position.components.z.value = self->position.components.z.value;
                spawnedActor->position.components.y.parts.units = self->position.components.y.parts.units;
            }
            statsTable = g_entityVariantStats;
            stats = statsTable[self->type] + (self->variant & 0xf);
            DropPickups(&self->position.coordinates, stats->dropTable);
            RemoveModel(self);
            return;
    }
    if ((data->legTimer & 1) == 0) {
        spawnedModel = CreateStageModel();
        if (spawnedModel != 0) {
            spawnedModel->flags = 1;
            spawnedModel->type = 3;
            spawnedModel->variant = 0;
            spawnedModel->spawnFlags |= 2;
            spawnedModel->position.components.x.parts.units = self->position.components.x.parts.units;
            spawnedModel->position.components.y.parts.units = self->position.components.y.parts.units;
            spawnedModel->position.components.z.parts.units = self->position.components.z.parts.units;
            spawnedModel->spawn.settings.spawnSetting = 0;
            spawnedModel->spawn.settings.spawnSetting2 = 0;
            spawnedModel->spawn.values.spawnValue2 = 4;
        }
    }
    data->legTimer++;
}

/* 0x800F71E0 */
void BonneDrache_Kimotoma_Init(Model *self)
{
    uint8_t flags;
    if (!AttachEntityModelDefault(self)) {
        RemoveModel(self);
        return;
    }
    self->maxLife = 1;
    self->life = 1;
    flags = self->flags;
    (*(uint32_t *)&self->velocity) = 0;
    self->rotation.roll = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = &g_bonneDracheKimotomaCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->flags = flags | 2;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F0DE8 */
void BonneDrache_SaulKada_Cruise(Model *self)
{
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    short *forwardSpeed;
    uint8_t unused;
    int reached;
    data->flags |= 1;
    if (self->phase == 0) {
        data->statusData.bytes.status = 0x70;
        data->flags |= BONNE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.z = -16;
        data->climb = 48;
        NEXT_RANDOM2();
        data->legTimer = g_bonneDracheCruiseTimes[g_randomSeed & 0xf];
        ENTITY_START_PHASE(self, 1);
    }
    forwardSpeed = &self->velocity.z;
    reached = ApproachMagnitude(forwardSpeed, self->acceleration.z, 1024);
    if (reached != 0) {
        *forwardSpeed = -1024;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, (int)(short)*forwardSpeed);
    if ((data->statusData.bytes.moveFlags & 8) == 0) {
        BonneDrache_ChooseNextState(self);
    }
}

uint8_t g_bonneDracheCruiseTimes[16] = { 60, 30, 60, 45, 60, 30, 60, 45, 60, 30, 60, 45, 60, 30, 60, 45 };

CollisionShape g_bonneDracheKimotomaCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x800FB440 */
CollisionShape g_bonneDracheSaulKadaCollisionShape = { -128, 128, -240, 240, -250, 250 };

/* 0x800F16B8 */
int BonneDrache_TurnTowardPlayer(Model *self, int maxTurnSpeed, int turnAcceleration, int tolerance)
{
    int angleDelta;
    short turnSpeed;
    uint32_t headingToPlayer;
    headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    angleDelta = ShortestAngleDelta12(self->rotation.heading, headingToPlayer);
    if ((uint32_t)(angleDelta + tolerance) <= (uint32_t)(tolerance * 2)) {
        return 0;
    }
    self->turnAcceleration = 0;
    if (angleDelta < 0) {
        self->turnAcceleration = -turnAcceleration;
    }
    if (angleDelta > 0) {
        self->turnAcceleration = turnAcceleration;
    }
    self->rotation.heading += (self->turnSpeed >> 4);
    turnSpeed = self->turnSpeed + self->turnAcceleration;
    self->turnSpeed = turnSpeed;
    if (turnSpeed > maxTurnSpeed) {
        self->turnSpeed = (short)maxTurnSpeed;
    }
    if ((int)self->turnSpeed < -maxTurnSpeed) {
        self->turnSpeed = -(short)maxTurnSpeed;
    }
    return angleDelta;
}
