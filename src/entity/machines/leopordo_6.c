#include "leopordo_move_pattern.h"
#include "actor_state_views.h"
#include "angles.h"
#include "tanks.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "game_functions.h"
#include "game_globals.h"
#include "leopordo_steps.h"
#include "machine_functions.h"
#include "model_state_views.h"
#include "player_record.h"
#include "random.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_allocators.h"
#include "life_and_energy.h"
int BonneTank_TurnAndCheckAligned();


/* 0x800EDAE0 */
void Leopordo_WatchForPlayer(Actor *self)
{
    int distanceToPlayer;
    int canSee;
    Player *player = &g_player;
    BonneTank_TurnToPlayerAfterDelay(self);
    distanceToPlayer = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
    canSee = BonneTank_CanSeePlayer(self, distanceToPlayer);
    if (canSee != 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    if (distanceToPlayer < 1600) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
    if (distanceToPlayer > 6200) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EEE14 */
void Leopordo_TurnTowardPlayerByMode(Actor *self)
{
    BonneTankData *data = BONNE_TANK_DATA(self);
    Player *player = &g_player;
    int heading;
    signed char turnSpeed;
    int currentAngle;
    short turretAngle;
    switch ((uint8_t)data->turretMode) {
        case 1:
            self->headPitchData.targetHeading =
                GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            heading =
                ShortestAngleDelta12(self->rotation.heading + self->moveHeading, self->headPitchData.targetHeading);
            if (heading == 0) {
                data->turretMode = 0;
                break;
            }
            data->turretTurnSpeed = heading > 0 ? 16 : -16;
            data->turretTurnStep = heading > 0 ? 16 : -16;
            data->turretMode = 2;
        case 2:
            turnSpeed = data->turretTurnSpeed += data->turretTurnStep;
            if ((uint32_t)(turnSpeed + 64) > 128) {
                int clampedSpeed = -64;
                if (turnSpeed > 0) {
                    clampedSpeed = 64;
                }
                data->turretTurnSpeed = clampedSpeed;
            }
            if (BonneTank_TurnAndCheckAligned(self) != 0) {
                data->turretMode = 3;
                data->turretTurnStep = -data->turretTurnStep;
            }
            break;
        case 3:
            self->moveHeading += data->turretTurnSpeed;
            turnSpeed = data->turretTurnSpeed += data->turretTurnStep;
            if ((uint32_t)(turnSpeed + 16) <= 32) {
                data->turretTurnSpeed = 0;
                data->turretMode = 5;
            }
            break;
        case 4:
            self->headPitchData.targetHeading =
                GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
        case 5:
            heading =
                ShortestAngleDelta12(self->rotation.heading + self->moveHeading, self->headPitchData.targetHeading);
            if (heading == 0) {
                data->turretMode = 0;
            } else {
                data->turretTurnSpeed = heading > 0 ? 32 : -32;
                data->turretMode = 6;
                case 6:
                    if (BonneTank_TurnAndCheckAligned(self) != 0) {
                        data->turretTurnStep = self->headPitchData.targetHeading - self->rotation.heading;
                        data->turretMode = 0;
                    }
            }
            break;
        case 7:
            heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            currentAngle = ShortestAngleDelta12(self->rotation.heading + self->moveHeading, heading);
            if ((uint32_t)(currentAngle + 32) > 64) {
                if (currentAngle > 0) {
                    self->moveHeading += 32;
                } else {
                    self->moveHeading -= 32;
                }
            } else {
                self->moveHeading = ShortestAngleDelta12(self->rotation.heading, heading);
            }
            break;
        case 8:
            turretAngle = self->moveHeading;
            currentAngle = turretAngle;
            if ((uint32_t)(currentAngle + 64) > 128) {
                if (currentAngle > 0) {
                    turretAngle -= 64;
                    self->moveHeading = turretAngle;
                } else {
                    turretAngle += 64;
                    self->moveHeading = turretAngle;
                }
            } else {
                self->moveHeading = 0;
                data->turretMode = 0;
            }
            break;
        case 9:
            heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates) + ANGLE_180;
            currentAngle = ShortestAngleDelta12(self->rotation.heading + self->moveHeading, heading);
            if ((uint32_t)(currentAngle + 32) > 64) {
                if (currentAngle > 0) {
                    self->moveHeading += 32;
                } else {
                    self->moveHeading -= 32;
                }
            } else {
                self->moveHeading = ShortestAngleDelta12(self->rotation.heading, heading);
            }
            break;
    }
    data->moveEvents &= ~BONNE_TANK_TURRET_AT_LIMIT;
    if (self->moveHeading > ANGLE_135) {
        self->moveHeading = ANGLE_135;
        data->moveEvents |= BONNE_TANK_TURRET_AT_LIMIT;
    }
    if (self->moveHeading < -ANGLE_135) {
        self->moveHeading = -ANGLE_135;
        data->moveEvents |= BONNE_TANK_TURRET_AT_LIMIT;
    }
}

/* 0x800EF674 */
void Leopordo_UpdateShooting(Actor *self)
{
    LeopordoMovePatternData *data = (LeopordoMovePatternData *)&self->data;
    int patternStart = 0;
    int timing;
    int timedMove;
    signed char duration;
    uint32_t random;
    switch (data->shootingState) {
        case 0:
            break;
        case 1:
            data->shootingState = 2;
            data->shotsLeft = 0;
            data->sightDelay = g_leopordoMoveTimings[patternStart];
        case 2: {
            uint8_t nextDuration;
            if ((data->sightDelay & 3) == 0) {
                timing = (signed char)g_leopordoMoveTimings[patternStart + data->shotsLeft];
                if (IsOffScreenAndFar(&self->position.coordinates, 0) != 0) {
                    timedMove = (-data->sightDelay >> 2) + 8;
                } else {
                    timedMove = ((timing >> 1) - data->sightDelay) >> 2;
                }
                data->timedMove = timedMove;
                data->actionFlags |= TANK_FIRE_SHOT;
            }
            if (--data->sightDelay == 0) {
                nextDuration = g_leopordoMoveTimings[patternStart + ++data->shotsLeft];
                data->shootingState = 3;
                data->sightDelay = nextDuration;
            }
            break;
        }
        case 3:
            if (--data->sightDelay == 0) {
                duration = g_leopordoMoveTimings[patternStart + ++data->shotsLeft];
                data->sightDelay = duration;
                if (duration != 0) {
                    data->shootingState = 2;
                } else {
                    random = NEXT_RANDOM2();
                    duration = g_leopordoSightDelays[random & 0xf];
                    data->sightDelay = duration;
                    data->shootingState = 0;
                }
            }
            break;
    }
}

/* 0x800EE3F0 */
void Leopordo_Die(Actor *self)
{
    Actor *spawnedActor;
    Model *spawnedModel;
    unsigned i;
    BonneTankData *data = BONNE_TANK_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            self->animation = 1;
            data->turnSpeed = 30;
            i = 1;
            do {
                spawnedModel = CreateCommonModel();
                if (spawnedModel != 0) {
                    spawnedModel->flags = 1;
                    spawnedModel->type = 8;
                    spawnedModel->variant = i;
                    spawnedModel->spawnFlags |= 2;
                    spawnedModel->position.components.x.parts.units = self->position.components.x.parts.units;
                    spawnedModel->position.components.y.parts.units = self->position.components.y.parts.units - 96;
                    spawnedModel->position.components.z.parts.units = self->position.components.z.parts.units;
                    spawnedModel->spawn.values.spawnValue = 192;
                    spawnedModel->spawn.values.spawnValue2 = 30;
                }
            } while (i-- > 0);
            CountEnemyDefeat();
            break;
        case 1:
            break;
        default:
            return;
    }
    if ((data->turnSpeed & 1) != 0) {
        self->tint = 0x4214;
    }
    if (data->turnSpeed < 15) {
        data->actionFlags |= TANK_NO_LOCK_ON;
    }
    if (--data->turnSpeed == 0) {
        ClearCollisionLinksForOwner(self);
        DropPickups(&self->position.coordinates, g_entityStats[self->type][self->variant].dropTable);
        spawnedActor = CreateActor();
        if (spawnedActor != 0) {
            spawnedActor->flags = 1;
            spawnedActor->type = 0xb;
            spawnedActor->subtype = 0;
            spawnedActor->variant = 0;
            spawnedActor->spawnFlags |= 2;
            spawnedActor->position.components.x.value = self->position.components.x.value;
            spawnedActor->position.components.z.value = self->position.components.z.value;
            spawnedActor->position.components.y.parts.units = self->position.components.y.parts.units - 200;
        }
        RemoveActor(self);
    }
}
