#include "angles.h"
#include "audio_state.h"
#include "blitzkrieg.h"
#include "blitzkrieg_calls.h"
#include "blitzkrieg_motion_tables.h"
#include "blitzkrieg_spot_tables.h"
#include "blitzkrieg_work.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_helpers.h"
#include "entity_model_parts.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "midosu.h"
#include "model_animation.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "sera.h"
#include "servbot_mole.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "zimmerman_glyde_gun.h"

/* 0x800F1918 */
void Blitzkrieg_CirclePlayerPlatform(Actor *self)
{
    uint8_t currentPhase;
    int foundSpot;
    int distanceXZ;
    int heading;
    uint32_t random;
    self->position.components.y.value = WORLD_UNITS(155);
    switch (self->phase) {
        case 0:
            g_blitzkriegData->soundTimer = 0;
            random = g_randomSeed;
            random = g_randomSeed = ((random << 1) + (random >> 31) + 1) ^ RANDOM_SEED_XOR;
            g_blitzkriegData->extra.timer = (random & 0x3f) + 120;
            g_blitzkriegData->statusData.status &= ~BLITZKRIEG_HIT;
            currentPhase = self->phase;
            self->animation = 0xf;
            self->headPitchData.speedLimit = -896;
            self->acceleration.z = -144;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->turnSpeed = 128;
            self->phase = currentPhase + 1;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            g_workVector.x = (int)g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x << 16;
            g_workVector.y = 0;
            g_workVector.z = (int)g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].z << 16;
            distanceXZ = GetDistanceXZ((const EntityPosition *)&g_workVector, &self->position.coordinates);
            if (1536 < (int)distanceXZ) {
                g_workVector.x = (int)self->position.components.x.parts.units -
                                 (int)g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x;
                g_workVector.y = 0;
                g_workVector.z = (int)self->position.components.z.parts.units -
                                 (int)g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].z;
                VectorNormal(&g_workVector, &g_workDirection);
                self->position.components.x.value =
                    g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x * 0x10000 + g_workDirection.x * 0x6000;
                self->position.components.z.value =
                    g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].z * 0x10000 + g_workDirection.z * 0x6000;
            }
            g_workPoint.parts.x = self->position.components.x.parts.units;
            g_workPoint.parts.y = 0;
            g_workPoint.parts.z = self->position.components.z.parts.units;
            heading = GetHeadingToShort(&g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x, &g_workPoint.parts.x);
            self->rotation.heading = (short)heading + 1024;
            if (g_blitzkriegData->extra.timer == 0) {
                NEXT_RANDOM2();
                if ((g_randomSeed & 3) == 0) {
                    self->step = 3;
                    ENTITY_RESET_PHASE(self);
                } else {
                    foundSpot = Blitzkrieg_PickRandomClearSpot(self);
                    if (foundSpot != 0) {
                        self->step = 6;
                        ENTITY_RESET_PHASE(self);
                    }
                }
            } else {
                g_blitzkriegData->extra.timer--;
            }
            break;
    }
    if ((g_blitzkriegData->statusData.status & BLITZKRIEG_PLAYER_OFF_FLOOR) == 0) {
        self->animation = 0xf;
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    Blitzkrieg_MoveWithSharedLevel(self);
}

/* 0x800F0394 */
void Blitzkrieg_ThrowGoodsAtPlayer(Actor *self)
{
    uint32_t seed;
    int value;
    switch (self->phase) {
        case 0:
            self->animation = 2;
            g_blitzkriegData->statusData.status &= ~BLITZKRIEG_HIT;
            self->phase++;
            return;
        case 1:
            if ((((g_blitzkriegData->statusData.status & BLITZKRIEG_HIT) != 0) ||
                 (value = Blitzkrieg_IsPlayerNearOrOffFloor(self), value != 0)) &&
                (g_blitzkriegData->statusData.status = g_blitzkriegData->statusData.status & ~BLITZKRIEG_HIT,
                 (g_blitzkriegData->statusData.status & 4) != 0)) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                g_blitzkriegData->extra.timer = 0;
                self->animation = 3;
                self->phase++;
                return;
            }
            break;
        case 2:
            TurnEntityToward((struct EntityBody *)self, g_blitzkriegData->headingToPlayer, (int)self->turnSpeed);
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                g_blitzkriegData->extra.timer++;
                if (g_blitzkriegData->extra.timer == 5) {
                    self->animation = 4;
                    self->phase++;
                }
                if ((ShortestAngleDelta12(self->rotation.heading, g_blitzkriegData->headingToPlayer) < 0
                         ? -ShortestAngleDelta12(self->rotation.heading, (uint32_t)g_blitzkriegData->headingToPlayer)
                         : ShortestAngleDelta12(self->rotation.heading, (uint32_t)g_blitzkriegData->headingToPlayer)) >
                    768) {
                    self->step = 1;
                    ENTITY_RESET_PHASE(self);
                } else {
                    self->previousAnimation = 0xff;
                }
                if ((((g_blitzkriegData->statusData.status & BLITZKRIEG_HIT) != 0) ||
                     (value = Blitzkrieg_IsPlayerNearOrOffFloor(self), value != 0)) &&
                    (g_blitzkriegData->statusData.status = g_blitzkriegData->statusData.status & ~BLITZKRIEG_HIT,
                     (g_blitzkriegData->statusData.status & 4) != 0)) {
                    self->step = 4;
                    ENTITY_RESET_PHASE(self);
                }
            }
            if (self->animationFrame == 5) {
                Blitzkrieg_ThrowAtPlayer(self);
                return;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                seed = NEXT_RANDOM2();
                g_blitzkriegData->extra.timer = (seed & 0x1f) + 30;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                g_blitzkriegData->statusData.status &= ~BLITZKRIEG_CANNOT_STAGGER;
            }
    }
}

/* 0x800F105C */
void Blitzkrieg_ChasePlayerUnderground(Actor *self)
{
    int currentPhase;
    uint32_t seed;
    currentPhase = self->phase;
    self->position.components.y.value = WORLD_UNITS(155);
    switch (currentPhase) {
        case 0:
            g_blitzkriegData->soundTimer = 0;
            seed = NEXT_RANDOM2();
            g_blitzkriegData->extra.timer = (seed & 0x1f) + 128;
            g_blitzkriegData->statusData.status &= ~BLITZKRIEG_HIT;
            self->headPitchData.speedLimit = -640;
            self->acceleration.z = -72;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->turnSpeed = 64;
            self->phase++;
        case 1:
            if (g_blitzkriegData->playerDistance < 768) {
                MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
                self->headPitchData.speedLimit = -896;
                self->phase++;
            } else {
                TurnEntityToward((struct EntityBody *)self, g_blitzkriegData->headingToPlayer, (int)self->turnSpeed);
                MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
                if (g_blitzkriegData->extra.timer == 0) {
                    Blitzkrieg_ChooseNextMove(self);
                } else {
                    g_blitzkriegData->extra.timer--;
                }
            }
            break;
        case 2:
            if (1792 < g_blitzkriegData->playerDistance) {
                self->headPitchData.speedLimit = -640;
                self->step = 2;
                self->phase = 1;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            break;
    }
    if ((g_blitzkriegData->statusData.status & BLITZKRIEG_PLAYER_OFF_FLOOR) != 0) {
        Blitzkrieg_ChooseStateFromPlayer(self);
    }
    Blitzkrieg_MoveWithSharedLevel(self);
}

/* 0x800F4470 */
uint32_t Blitzkrieg_PickRandomClearSpot(Actor *unusedActor)
{
    int16_t angle;
    EntityPosition start;
    EntityPosition end;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];

    NEXT_RANDOM2();
    g_blitzkriegData->spotDistance = g_blitzkriegDistancePicks.spot[g_randomSeed & 7];
    angle = (g_randomSeed >> 3) & 7;
    angle <<= 9;
    g_workVector = BuildScaledAngleVector(angle, g_blitzkriegSpotDistances[g_blitzkriegData->spotDistance]);
    start.x.value = g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x * 0x10000 + (g_workVector.x >> 1);
    start.y.value = WORLD_UNITS(155);
    start.z.value = g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].z * 0x10000 + (g_workVector.z >> 1);
    end.x.value = g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x * 0x10000 - (g_workVector.x >> 1);
    end.y.value = WORLD_UNITS(155);
    end.z.value = g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].z * 0x10000 - (g_workVector.z >> 1);
    if (TestLineMapCollision(&start, &start, &g_blitzkriegSmallCollisionShape, 2) == 0) {
        if (TestLineMapCollision(&end, &end, &g_blitzkriegSmallCollisionShape, 2) == 0) {
            g_blitzkriegData->targetX = start.x.value >> 16;
            g_blitzkriegData->targetZ = start.z.value >> 16;
            g_blitzkriegData->moveHeading = angle + ANGLE_180;
            return 1;
        }
    }
    return 0;
}

/* 0x800F38A4 */
void AddBlitzkriegHitShapes(Actor *self, int mode)
{
    uint32_t flag;
    uint32_t i;
    PartPosition *partPosition;
    uint8_t animation;
    short attackPower;

    flag = 0x80000000;
    if (!(self->flags & ENTITY_VISIBLE)) {
        flag = 0xff000000;
    }
    g_blitzkriegData->mainHit.x = self->previousPosition.x.parts.units;
    g_blitzkriegData->mainHit.z = self->previousPosition.z.parts.units;
    g_blitzkriegData->mainHit.flags = 0;
    for (i = 0; i < 3; i++) {
        g_blitzkriegData->chainHits[i].x = self->previousPosition.x.parts.units;
        g_blitzkriegData->chainHits[i].z = self->previousPosition.z.parts.units;
        g_blitzkriegData->chainHits[i].flags = 0;
    }
    switch (mode) {
        case 0:
            g_blitzkriegHitPoints[0].x = self->position.components.x.parts.units;
            g_blitzkriegHitPoints[0].y = self->position.components.y.parts.units - 64;
            g_blitzkriegHitPoints[0].z = self->position.components.z.parts.units;
            partPosition = GetModelPartPosition(self, 0x10);
            AddHitCapsule(&g_blitzkriegHitPoints[0].x, 32, &partPosition->x, 32, &g_blitzkriegData->mainHit,
                          (self->index << 24) | 0x401000,
                          flag | 0xa0000 | g_entityStats[self->type][self->statsRow].contactDamage);
            g_blitzkriegHitPoints[1] = *GetModelPartPosition(self, g_blitzkriegChainParts[0]);
            for (i = 0; i < 3; i++) {
                g_blitzkriegHitPoints[i & 1] = *GetModelPartPosition(self, g_blitzkriegChainParts[i + 1]);
                AddHitCapsule(&g_blitzkriegHitPoints[(i + 1) & 1].x, 12, &g_blitzkriegHitPoints[i & 1].x, 12,
                              &g_blitzkriegData->chainHits[i], (self->index << 24) | 0x481000,
                              flag | 0xa0000 | g_entityStats[self->type][self->statsRow].contactDamage);
            }
            break;
        case 1:
            g_blitzkriegHitPoints[0].x = self->position.components.x.parts.units;
            g_blitzkriegHitPoints[0].y = self->position.components.y.parts.units - 64;
            g_blitzkriegHitPoints[0].z = self->position.components.z.parts.units;
            partPosition = GetModelPartPosition(self, 0x10);
            AddHitCapsule(&g_blitzkriegHitPoints[0].x, 32, &partPosition->x, 32, &g_blitzkriegData->mainHit,
                          (self->index << 24) | 0x481000,
                          flag | 0xa0000 | g_entityStats[self->type][self->statsRow].contactDamage);
            break;
        case 2:
            g_blitzkriegHitPoints[0].x = self->position.components.x.parts.units;
            g_blitzkriegHitPoints[0].y = self->position.components.y.parts.units - 160;
            g_blitzkriegHitPoints[0].z = self->position.components.z.parts.units;
            AddHitSphere(&g_blitzkriegHitPoints[0].x, &g_blitzkriegData->mainHit, (self->index << 24) | 0x400020,
                         flag | 0xa0000 |
                             g_entityStats[self->type][self->statsRow].secondAttackDamageData.secondAttackDamage);
            break;
        case 3:
            partPosition = GetModelPartPosition(self, 1);
            animation = self->animation;
            if (animation == 0x10 || animation == 0x12) {
                attackPower = g_entityStats[self->type][self->statsRow].hitRadiusData.hitRadius;
            } else if (animation == 0x11) {
                attackPower = g_entityStats[self->type][self->statsRow].reputationCost;
            } else {
                attackPower = g_entityStats[self->type][self->statsRow].secondAttackDamageData.secondAttackDamage;
            }
            AddHitSphere(&partPosition->x, &g_blitzkriegData->mainHit, (self->index << 24) | 0x400028,
                         flag | 0xa0000 | attackPower);
            g_blitzkriegHitPoints[1] = *GetModelPartPosition(self, g_blitzkriegChainParts[0]);
            for (i = 0; i < 3; i++) {
                g_blitzkriegHitPoints[i & 1] = *GetModelPartPosition(self, g_blitzkriegChainParts[i + 1]);
                AddHitCapsule(&g_blitzkriegHitPoints[(i + 1) & 1].x, 12, &g_blitzkriegHitPoints[i & 1].x, 12,
                              &g_blitzkriegData->chainHits[i], (self->index << 24) | 0x481000,
                              flag | 0xa0000 | attackPower);
            }
            break;
    }
}

/* 0x800F42AC */
void Blitzkrieg_MoveWithSharedLevel(Actor *self)
{
    EntityPosition soundSpot;
    uint32_t random;
    if (TestEntityMapCollision(self) != 0 || IsInCellArea(&self->position.coordinates, &g_blitzkriegArenaCells) == 0) {
        g_blitzkriegData->cloaking = 1;
    } else {
        g_blitzkriegData->cloaking = 0;
    }
    Blitzkrieg_StepSharedLevel(self);
    self->position.components.y.value += (uint32_t)(int32_t)g_blitzkriegData->cloakLevel << 16;
    Blitzkrieg_ClampSpeed(self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        g_workPoint.parts = MakeHeadingVectorXZ(self->rotation.heading, 128);
        random = NEXT_RANDOM2();
        g_workPoint.parts.x =
            (random & 0x1f) + (uint16_t)(self->position.components.x.parts.units - 32) + g_workPoint.parts.x;
        g_workPoint.parts.z =
            ((random >> 5) & 0x1f) + (uint16_t)(self->position.components.z.parts.units - 32) + g_workPoint.parts.z;
        Blitzkrieg_SpawnSmokePuffType7(self, (unsigned int *)&g_workPoint);
    }
    if (g_blitzkriegData->soundTimer == 0) {
        soundSpot.x.value = self->position.components.x.value;
        soundSpot.y.value = 0;
        soundSpot.z.value = self->position.components.z.value;
        PlaySoundAt(SOUND_BLITZKRIEG_UNDERGROUND_RUMBLE, &soundSpot);
        g_blitzkriegData->soundTimer = 18;
    } else {
        g_blitzkriegData->soundTimer--;
    }
    if ((g_blitzkriegData->statusData.status & BLITZKRIEG_DEFEATED) != 0) {
        self->step = 13;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F1C0C */
void Blitzkrieg_MoveToLeapSpot(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    EntityPosition soundSpot;
    ResidualVector heading;
    uint32_t random;
    self->position.components.y.value = WORLD_UNITS(155);
    switch (self->phase) {
        case 0:
            g_blitzkriegData->soundTimer = 0;
            g_blitzkriegData->statusData.status &= ~(BLITZKRIEG_HIT | BLITZKRIEG_PICKING_RANDOM_SPOTS);
            self->animation = 0xf;
            self->headPitchData.speedLimit = -896;
            self->acceleration.z = -144;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->turnSpeed = 768;
            self->phase++;
        case 1:
            if (Blitzkrieg_MoveTowardTargetPoint(self) != 0) {
                if ((g_blitzkriegData->statusData.status & BLITZKRIEG_SURFACE_AT_SPOT) != 0) {
                    g_blitzkriegData->statusData.status &= ~BLITZKRIEG_SURFACE_AT_SPOT;
                    self->step = 3;
                } else {
                    self->rotation.heading = g_blitzkriegData->moveHeading;
                    switch (g_blitzkriegData->spotDistance) {
                        case 0:
                            self->step = 7;
                            break;
                        case 1:
                            self->step = 8;
                            break;
                        case 2:
                            self->step = 9;
                            break;
                    }
                }
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    g_blitzkriegData->cloaking = 1;
    Blitzkrieg_StepSharedLevel(self);
    self->position.components.y.value += (uint32_t)(int32_t)g_blitzkriegData->cloakLevel << 16;
    Blitzkrieg_ClampSpeed(self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        heading = MakeHeadingVectorXZ(self->rotation.heading, 128);
        g_workPoint.parts = heading;
        random = NEXT_RANDOM2();
        g_workPoint.parts.x =
            (random & 0x1f) + (uint16_t)(self->position.components.x.parts.units - 32) + g_workPoint.parts.x;
        g_workPoint.parts.z =
            ((random >> 5) & 0x1f) + (uint16_t)(self->position.components.z.parts.units - 32) + g_workPoint.parts.z;
        Blitzkrieg_SpawnSmokePuffType7(self, (unsigned int *)&g_workPoint);
    }
    if (g_blitzkriegData->soundTimer == 0) {
        soundSpot.x.value = self->position.components.x.value;
        soundSpot.y.value = 0;
        soundSpot.z.value = self->position.components.z.value;
        PlaySoundAt(SOUND_BLITZKRIEG_UNDERGROUND_RUMBLE, &soundSpot);
        g_blitzkriegData->soundTimer = 18;
    } else {
        g_blitzkriegData->soundTimer--;
    }
    if ((g_blitzkriegData->statusData.status & BLITZKRIEG_DEFEATED) != 0) {
        self->step = 13;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F15EC */
void Blitzkrieg_ApproachPlayerPlatform(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    self->position.components.y.value = WORLD_UNITS(155);
    switch (self->phase) {
        case 0:
            if (TestEntityMapCollision((EntityBody *)self) != 0 ||
                IsInCellArea(&self->position.coordinates, &g_blitzkriegArenaCells) == 0) {
                g_blitzkriegData->cloaking = 1;
                g_blitzkriegData->cloakLevel = 240;
            } else {
                g_blitzkriegData->cloaking = 0;
                g_blitzkriegData->cloakLevel = 0;
            }
            g_blitzkriegData->soundTimer = 0;
            g_blitzkriegData->statusData.status &= ~BLITZKRIEG_HIT;
            self->animation = 0xf;
            self->headPitchData.speedLimit = -896;
            self->acceleration.z = -144;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->turnSpeed = 128;
            self->phase++;
            break;
        case 1:
            g_workPoint.point.x = self->position.components.x.parts.units;
            g_workPoint.point.y = 0;
            g_workPoint.point.z = self->position.components.z.parts.units;
            if (g_blitzkriegData->statusData.status & BLITZKRIEG_NEAR_PLAYER_AREA_CENTER) {
                MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
                g_workPoint.point.x = self->position.components.x.parts.units;
                g_workPoint.point.y = 0;
                g_workPoint.point.z = self->position.components.z.parts.units;
                if (GetDistanceXZShort(&g_workPoint.point.x, &g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x) >
                    1536) {
                    g_workVector.x = self->position.components.x.parts.units -
                                     g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x;
                    g_workVector.y = 0;
                    g_workVector.z = self->position.components.z.parts.units -
                                     g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].z;
                    VectorNormal(&g_workVector, &g_workDirection);
                    self->position.components.x.value =
                        (g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x << 16) + g_workDirection.x * 0x6000;
                    self->position.components.z.value =
                        (g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].z << 16) + g_workDirection.z * 0x6000;
                    self->rotation.heading =
                        GetHeadingToShort(&g_workPoint.point.x,
                                          &g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x) -
                        1024;
                    self->step = 5;
                    ENTITY_RESET_PHASE(self);
                }
            } else {
                TurnEntityToward((struct EntityBody *)self, g_blitzkriegData->headingToPlayer, self->turnSpeed);
                MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
                g_workPoint.point.x = self->position.components.x.parts.units;
                g_workPoint.point.y = 0;
                g_workPoint.point.z = self->position.components.z.parts.units;
                if (GetDistanceXZShort(&g_workPoint.point.x,
                                       &g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x) <= 1536) {
                    g_workVector.x = self->position.components.x.parts.units -
                                     g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x;
                    g_workVector.y = 0;
                    g_workVector.z = self->position.components.z.parts.units -
                                     g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].z;
                    VectorNormal(&g_workVector, &g_workDirection);
                    self->position.components.x.value =
                        (g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x << 16) + g_workDirection.x * 0x6000;
                    self->position.components.z.value =
                        (g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].z << 16) + g_workDirection.z * 0x6000;
                    self->rotation.heading =
                        GetHeadingToShort(&g_workPoint.point.x,
                                          &g_blitzkriegAreaCenters[g_blitzkriegData->playerArea].x) -
                        1024;
                    self->step = 5;
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
    }
    if (!(g_blitzkriegData->statusData.status & BLITZKRIEG_PLAYER_OFF_FLOOR)) {
        self->animation = 0xf;
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    Blitzkrieg_MoveWithSharedLevel(self);
}
