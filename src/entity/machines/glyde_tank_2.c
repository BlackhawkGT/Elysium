#include "frame_counter.h"
#include "flag_names.h"
#include "glyde_tank_movement.h"
#include "glyde_tank_player_target.h"
#include "angles.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "tanks.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_allocators.h"
#include "life_and_energy.h"

/* 0x800EE5D4 */
void TurnTowardTargetAngles(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    int turnStep;
    int delta;
    turnStep = (short)self->pitchSpeed;
    delta = ShortestAngleDelta12(self->rotation.pitch, data->groundPitch);
    if ((uint32_t)(delta + turnStep) <= (uint32_t)(turnStep * 2)) {
        self->rotation.pitch = data->groundPitch;
    } else {
        if (delta > 0) {
            self->rotation.pitch += (short)self->pitchSpeed;
        } else {
            self->rotation.pitch -= (short)self->pitchSpeed;
        }
        self->pitchSpeed += (short)self->pitchAcceleration;
    }
    turnStep = self->turnSpeed;
    delta = ShortestAngleDelta12(self->rotation.roll, data->groundRoll);
    if ((uint32_t)(delta + turnStep) <= (uint32_t)(turnStep * 2)) {
        self->rotation.roll = data->groundRoll;
    } else {
        if (delta > 0) {
            self->rotation.roll += self->turnSpeed;
        } else {
            self->rotation.roll -= self->turnSpeed;
        }
        self->turnSpeed += (short)self->turnAcceleration;
    }
}

/* 0x800EF380 */
void GlydeTank_TurnTowardNearestTarget(Actor *self)
{
    EntityBody *target;
    int angle;
    int delta;
    int heading;
    EntityPosition aimPoint = {0}; /* original stack */
    GlydeTank_FindNearestTarget(self, &target);
    aimPoint.x.parts.units =
        (((uint16_t)target->position.components.x.parts.units - (uint16_t)target->previousPosition.x.parts.units) *
         16) +
        (uint16_t)target->position.components.x.parts.units;
    aimPoint.y.parts.units =
        (((uint16_t)target->position.components.y.parts.units - (uint16_t)target->previousPosition.y.parts.units) * 8) +
        (uint16_t)target->position.components.y.parts.units;
    aimPoint.z.parts.units =
        (((uint16_t)target->position.components.z.parts.units - (uint16_t)target->previousPosition.z.parts.units) *
         16) +
        (uint16_t)target->position.components.z.parts.units;
    angle = GetHeadingTo(&aimPoint, &self->position.coordinates);
    delta = ShortestAngleDelta12(self->rotation.heading + self->moveHeading, angle);
    if (delta + 32U > 64) {
        if (delta > 0) {
            heading = (uint16_t)self->moveHeading + 32;
        } else {
            heading = (uint16_t)self->moveHeading - 32;
        }
    } else {
        heading = ShortestAngleDelta12(self->rotation.heading, angle);
    }
    self->moveHeading = heading;
}

/* 0x800EE3A4 */
void GlydeTank_GlydesBase_ChaseTarget(Actor *self)
{
    GlydeTankData *data;
    EntityBody *target;
    int distance;
    int headingToTarget;
    signed char timer;
    data = GLYDE_TANK_DATA(self);
    distance = GetDistanceToPlayerTarget(self, &target);
    switch (self->phase) {
        case 0:
            self->animation = 0;
            self->acceleration.z = -8;
            data->actionFlags = 1;
            data->moveFlags = (data->moveFlags & 0x3e) | 1;
            ENTITY_START_PHASE(self, 1);
            data->attackStage = 0;
        case 1:
            headingToTarget = GetHeadingTo(&target->position.coordinates, &self->position.coordinates);
            if ((unsigned)(ShortestAngleDelta12(self->rotation.heading, headingToTarget) + 768) >= ANGLE_135) {
                timer = --data->waitTimer;
                if (timer == 0) {
                    data->targetHeading = headingToTarget;
                    data->deathTimer = g_glydesBaseTankTurnRates[NEXT_RANDOM2() & 0xf];
                    ENTITY_START_PHASE(self, 2);
                }
            } else {
                data->waitTimer = g_glydeTankWaitTimes[NEXT_RANDOM2() & 0xf];
                if (self->variant != 0) {
                    ENTITY_START_PHASE(self, 2);
                }
            }
            if (self->variant == 0) {
                MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            }
            break;
        case 2:
            if (self->variant == 0) {
                if (TurnAndMoveTowardHeading(self, 0, (signed char)data->deathTimer) != 0) {
                    ENTITY_START_PHASE(self, 1);
                }
            } else {
                ENTITY_START_PHASE(self, 3);
                data->deathTimer = g_glydesBaseTankAimTimes[NEXT_RANDOM2() & 0xf];
                data->attackStage = 1;
            }
            break;
        case 3:
            timer = --data->deathTimer;
            if (timer == 0) {
                ENTITY_START_PHASE(self, 4);
                data->deathTimer = (NEXT_RANDOM2() & 0x1f) + 30;
                data->attackStage = 0;
            }
            GlydeTank_UpdateAimState(self);
            break;
        case 4:
            timer = --data->deathTimer;
            if (timer == 0) {
                ENTITY_START_PHASE(self, 1);
            }
            break;
    }
    if (self->variant == 0) {
        if (ApproachHorizontalSpeed((struct EntityBody *)self, 0) != 0) {
            self->velocity.z = 0;
        }
        GlydeTank_PlayMoveSound(self, data);
        if (distance < 6000) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800EFF38 */
void GlydeTank_TurnTowardPlayer(Actor *self)
{
    EntityBody *target;
    int angle;
    int delta;
    int heading;
    EntityPosition aimPoint = {0}; /* original stack */
    GetDistanceToPlayerTarget(self, &target);
    aimPoint.x.parts.units =
        (((uint16_t)target->position.components.x.parts.units - (uint16_t)target->previousPosition.x.parts.units) *
         16) +
        (uint16_t)target->position.components.x.parts.units;
    aimPoint.y.parts.units =
        (((uint16_t)target->position.components.y.parts.units - (uint16_t)target->previousPosition.y.parts.units) * 8) +
        (uint16_t)target->position.components.y.parts.units;
    aimPoint.z.parts.units =
        (((uint16_t)target->position.components.z.parts.units - (uint16_t)target->previousPosition.z.parts.units) *
         16) +
        (uint16_t)target->position.components.z.parts.units;
    angle = GetHeadingTo(&aimPoint, &self->position.coordinates);
    delta = ShortestAngleDelta12(self->rotation.heading + self->moveHeading, angle);
    if (delta + 32U > 64) {
        if (delta > 0) {
            heading = (uint16_t)self->moveHeading + 32;
        } else {
            heading = (uint16_t)self->moveHeading - 32;
        }
    } else {
        heading = ShortestAngleDelta12(self->rotation.heading, angle);
    }
    self->moveHeading = heading;
}

/* 0x800EE8F8 */
void GlydeTank_GlydesBase_ChasePlayer(Actor *self)
{
    GlydeTankData *data;
    uint32_t random;
    int distance;
    EntityBody *target;
    data = GLYDE_TANK_DATA(self);
    GetDistanceToPlayerTarget(self, &target);
    distance = GetDistanceXZ(&target->position.coordinates, &self->position.coordinates);
    GlydeTank_CheckPlayerAhead(self, distance);
    if (distance < 5000 || data->attackStage != 0) {
        GlydeTank_UpdateAimState(self);
    }
    if (distance > 5200) {
        random = NEXT_RANDOM2();
        data->fireTimer = g_glydesBaseAGlydeTankCooldownTimes[random & 7];
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    if ((g_frameCounter & 3) == 0 && self->velocity.z <= -224) {
        GlydeTank_SpawnSmokePuffRing(self);
    }
    GlydeTank_PlayMoveSound(self, data);
}

/* 0x800EF0CC */
uint32_t GlydeTank_CollideWithAreaZone(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    int areaZone;
    data->moveEvents &= ~4;
    if ((data->actionFlags & GLYDE_TANK_IGNORES_AREA_ZONES) == 0) {
        areaZone = FindAreaZone(&self->position.coordinates);
        if (areaZone != 0) {
            CollideEntityWithAreaZone((struct EntityBody *)self, areaZone);
            data->moveEvents |= 4;
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x800EE3DC */
void GlydeTank_Defeat(Actor *self)
{
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    signed char timer;
    Actor *spawnedActor;
    Model *spawnedModel;
    int i;
    int previous;
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            self->animation = 1;
            data->deathTimer = 30;
            CountEnemyDefeat();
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
                    spawnedModel->spawn.values.spawnValue = 0xc0;
                    spawnedModel->spawn.values.spawnValue2 = 30;
                }
                previous = i;
                i--;
            } while (previous != 0);
            break;
        case 1:
            break;
        default:
            return;
    }
    if ((data->deathTimer & 1) != 0) {
        self->tint = 0x4214;
    }
    timer = data->deathTimer - 1;
    data->deathTimer = timer;
    if (timer == 0) {
        ClearCollisionLinksForOwner(self);
        spawnedActor = CreateActor();
        if (spawnedActor != 0) {
            spawnedActor->flags = 1;
            spawnedActor->type = 0x2d;
            spawnedActor->subtype = 0;
            spawnedActor->variant = 0;
            spawnedActor->spawnFlags |= 2;
            spawnedActor->position.components.x.value = self->position.components.x.value;
            spawnedActor->position.components.z.value = self->position.components.z.value;
            spawnedActor->position.components.y.parts.units = self->position.components.y.parts.units - 200;
        }
        DropPickups(&self->position.coordinates, g_entityStats[self->type]->dropTable);
        ClearCollisionLinksForOwner(self);
        RemoveActor(self);
    }
}

/* 0x800EF140 */
void GlydeTank_UpdateMovementPhase(Actor *self)
{
    int reached;
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    switch (data->moveMode) {
        case 1:
            if ((data->moveFlags & TANK_NO_THROTTLE) == 0) {
                self->acceleration.z = -8;
                reached = ApproachHorizontalSpeed((struct EntityBody *)self, 224);
                if (reached != 0) {
                    self->velocity.z = -224;
                    data->moveFlags |= TANK_TOP_SPEED_LEVEL;
                }
            }
        case 2:
            if ((data->moveFlags & TANK_NO_THROTTLE) == 0) {
                self->acceleration.z = -8;
            }
            if (data->groundPitch < -64) {
                data->moveMode = 3;
                data->moveFlags &= 0xc1;
                self->pitchSpeed = 4;
                self->pitchAcceleration = 2;
            }
            if (data->groundPitch > 64) {
                data->moveMode = 4;
                data->moveFlags &= 0xc1;
                self->pitchSpeed = 4;
                self->pitchAcceleration = 2;
                return;
            }
            break;
        case 3:
            if ((data->moveFlags & (TANK_NO_THROTTLE | TANK_TOP_SPEED_CLIMBING)) == 0) {
                self->acceleration.z = -8;
                reached = ApproachHorizontalSpeed((struct EntityBody *)self, 288);
                if (reached != 0) {
                    self->velocity.z = -288;
                    data->moveFlags |= TANK_TOP_SPEED_CLIMBING;
                }
            }
            if (data->groundPitch >= 0) {
                data->moveMode = 1;
                data->moveFlags |= 2;
                return;
            }
            break;
        case 4:
            if ((data->moveFlags & (TANK_NO_THROTTLE | TANK_TOP_SPEED_DESCENDING)) == 0) {
                self->acceleration.z = -8;
                reached = ApproachHorizontalSpeed((struct EntityBody *)self, 160);
                if (reached != 0) {
                    self->velocity.z = -160;
                    data->moveFlags |= TANK_TOP_SPEED_DESCENDING;
                }
            }
            if (data->groundPitch <= 0) {
                data->moveMode = 1;
                data->moveFlags |= 4;
            }
    }
}

/* 0x800EEF30 */
void GlydeTank_DefeatAndSetGameFlag(Actor *self)
{
    signed char timer;
    Actor *spawnedActor;
    Model *spawnedModel;
    int i;
    int previous;
    GlydeTankData *data = GLYDE_TANK_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            self->animation = 1;
            data->deathTimer = 30;
            CountEnemyDefeat();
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
                    spawnedModel->spawn.values.spawnValue = 0xc0;
                    spawnedModel->spawn.values.spawnValue2 = 30;
                }
                previous = i;
                i--;
            } while (previous != 0);
            break;
        case 1:
            break;
        default:
            return;
    }
    if ((data->deathTimer & 1) != 0) {
        self->tint = 0x4214;
    }
    timer = data->deathTimer - 1;
    data->deathTimer = timer;
    if (timer == 0) {
        ClearCollisionLinksForOwner(self);
        spawnedActor = CreateActor();
        if (spawnedActor != 0) {
            spawnedActor->flags = 1;
            spawnedActor->type = 0x2d;
            spawnedActor->subtype = 0;
            spawnedActor->variant = 0;
            spawnedActor->spawnFlags |= 2;
            spawnedActor->position.components.x.value = self->position.components.x.value;
            spawnedActor->position.components.z.value = self->position.components.z.value;
            spawnedActor->position.components.y.parts.units = self->position.components.y.parts.units - 200;
            spawnedActor->spawn.settings.spawnSetting = 0;
        }
        g_glydesBaseEnemiesLeft--;
        if (g_glydesBaseEnemiesLeft == 0) {
            if (spawnedActor != 0) {
                spawnedActor->spawn.settings.spawnSetting = 3;
            }
            SetGameFlag(FLAG_GLYDES_BASE_CARD_KEY_3_DROPPED);
            spawnedModel = CreateStageModel();
            if (spawnedModel != 0) {
                spawnedModel->flags = 1;
                spawnedModel->type = 0x42;
                spawnedModel->spawnFlags |= 2;
                spawnedModel->subtype = 0;
                spawnedModel->variant = 0;
                spawnedModel->position = self->position;
                spawnedModel->spawn.settings.spawnSetting = 2;
                spawnedModel->velocity.z = 0;
                spawnedModel->position.components.y.parts.units -= 256;
                spawnedModel->velocity.x = 0;
                spawnedModel->velocity.y = -512;
            }
        }
        DropPickups(&self->position.coordinates, g_entityStats[self->type]->dropTable);
        ClearCollisionLinksForOwner(self);
        RemoveActor(self);
    }
}

uint8_t g_glydesBaseTankTurnRates[16] = {
    16, 24, 16, 32, 16, 24, 16, 32, 16, 24, 16, 32, 16, 24, 16, 32,
};
