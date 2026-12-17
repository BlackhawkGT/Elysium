#include "ps1_libc.h"
#include "quailbon_path.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "machine_functions.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "quailbon.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "game_macros.h"
#include "quailbon_target_cells.h"
#include "scene_data.h"
#include "pose.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "model_part_transform_views.h"

/* 0x800EE84C */
void Quailbon_AttackWithArms(Actor *self, QuailbonData *data)
{
    short armSpot[4];
    short firstArm[4];
    short secondArm[4];
    data->status |= QUAILBON_BUSY;
    switch ((uint8_t)data->actionData.bytes.actionPhase) {
        case 0:
            data->actionData.bytes.actionPhase++;
            self->animation = 8;
            return;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                data->actionData.bytes.actionPhase = 2;
                data->actionTimer = 60;
                self->animation = 9;
                PlaySoundAt(0x1be, &self->position.coordinates);
                return;
            }
            break;
        case 2:
            if ((signed char)self->animationPose == 12) {
                PlaySoundAt(0x1b9, &self->position.coordinates);
            }
            armSpot[0] = 0;
            armSpot[1] = 288;
            armSpot[2] = -288;
            TransformPointByModelPart(self, 3, armSpot, firstArm);
            armSpot[1] = 288;
            armSpot[2] = 288;
            TransformPointByModelPart(self, 4, armSpot, secondArm);
            AddHitCapsule(firstArm, 40, secondArm, 40, &data->hit,
                          (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x402000),
                          HIT_NO_DAMAGE_FROM_OBJECTS | HIT_ATTACK | HIT_KNOCKDOWN | 0x20);
            if (--data->actionTimer == 0) {
                data->actionData.bytes.actionPhase++;
                self->animation = 10;
                return;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                data->actionData.actionAndPhase = 1;
                data->status &= ~QUAILBON_BUSY;
            }
            break;
    }
}

/* 0x800EE7BC */
void Quailbon_PlayTurnAnimation(Actor *self, QuailbonData *data)
{
    if ((uint8_t)data->actionData.bytes.actionPhase == 0) {
        data->actionData.bytes.actionPhase++;
        self->pitchSpeed = 0;
        self->animation = 1;
    }
    if (--self->pitchSpeed == -1) {
        self->pitchSpeed = 23;
        PlaySoundAt(SOUND_QUAILBON_TURN, &self->position.coordinates);
    }
}

/* 0x800EE2F0 */
void Quailbon_AimAtPlayer(Actor *self)
{
    int distance;
    const EntityPosition *playerPosition = &g_player.position.coordinates;
    short origin[2];
    short toPlayer[2];
    distance = GetDistanceXZ(&self->position.coordinates, playerPosition) - 200;
    if (distance < 0) {
        distance = 1;
    }
    origin[0] = 0;
    origin[1] = 0;
    toPlayer[0] = distance;
    toPlayer[1] = -190 - (playerPosition->y.value >> 16);
    self->headTurnData.aimPitch = ShortestAngleDelta12(ANGLE_90, GetAngleTo2D(origin, toPlayer));
    origin[0] = 140;
    origin[1] = 0;
    toPlayer[0] = 0;
    toPlayer[1] = distance;
    distance = ShortestAngleDelta12(0, GetAngleTo2D(origin, toPlayer));
    self->acceleration.z = -distance;
    self->acceleration.x = distance;
    self->headTurnData.aimPitch += distance >> 1;
}

/* 0x800ED51C */
void Quailbon_RecoilFromHit(Actor *self)
{
    int turning;
    QuailbonData *data = QUAILBON_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 1;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->animation = 14;
            break;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                turning = Quailbon_TurnAimToward(self, self->rotation.heading);
                if (turning == 0) {
                    self->step = 10;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
            }
            break;
    }
}

/* 0x800EF860 */
uint32_t Quailbon_TargetPlayer(Actor *self)
{
    uint32_t switched;
    uint32_t aligned;
    QuailbonData *data = QUAILBON_DATA(self);
    switched = 0;
    aligned = Quailbon_IsAlignedToGrid(self);
    if (aligned != 0) {
        if ((data->status & QUAILBON_BUSY) == 0) {
            if (self->variant == 0 && Quailbon_CheckAdjacentCells(self) != 0) {
                self->step = 8;
                data->target = 0;
                Quailbon_MoveToPatrolCell(self);
                switched = 1;
            } else {
                QUAILBON_DATA(self)->target = (uint8_t *)&g_player;
            }
        }
    } else {
        QUAILBON_DATA(self)->target = (uint8_t *)&g_player;
    }
    return switched;
}

/* 0x800ECFC8 */
void Quailbon_TurnBeforeFastMove(Actor *self)
{
    QuailbonData *data = QUAILBON_DATA(self);
    int turnLeft;
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->animation = 1;
            data->actionData.actionAndPhase = 0;
            self->pitchSpeed = 0;
        case 1:
            turnLeft = TurnEntityToward((struct EntityBody *)self, data->goalHeading, 64);
            if (turnLeft == 0) {
                self->phase++;
                self->animation = 17;
                PlaySoundAt(0x1c1, &self->position.coordinates);
            }
            if (--self->pitchSpeed == -1) {
                self->pitchSpeed = 23;
                PlaySoundAt(SOUND_QUAILBON_TURN, &self->position.coordinates);
            }
            break;
        case 2:
            if ((signed char)self->animationStatus >= 0) {
                return;
            }
            self->step = 4;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800ED424 */
void Quailbon_PauseAfterFastMove(Actor *self)
{
    QuailbonData *data = QUAILBON_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->animation = 18;
            return;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                self->phase = 2;
                self->animation = 19;
                data->stepTimer = 60;
                PlaySoundAt(0x1c2, &self->position.coordinates);
                return;
            }
            break;
        case 2:
            data->stepTimer--;
            if (data->stepTimer == 0) {
                self->animation = 20;
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EE5FC */
int Quailbon_FindReachableTarget(Actor *self, QuailbonData *data)
{
    int i;
    int gridDistance;
    int cellX;
    int cellZ;
    Model *target;
    short x;
    short z;
    if ((data->status & QUAILBON_BUSY) == 0) {
        for (i = 0; i < 4; i++) {
            target = g_quailbonTargets[i];
            x = target->position.components.x.parts.units;
            if ((x <= 2560 || target->position.components.z.parts.units >= -2048) && (target->flags & 1) != 0 &&
                target->spawn.settings.spawnSetting == 0 && target->spawn.settings.spawnSetting2 == 0) {
                cellX = (x + 3072) >> 10;
                z = target->position.components.z.parts.units;
                cellZ = (z + 3584) >> 10;
                if (self->position.components.y.parts.units == target->position.components.y.parts.units &&
                    g_quailbonGrid[cellX + cellZ * 7] == 0) {
                    if ((uint32_t)(gridDistance = GetClearGridDistance(self, self->rotation.heading, x, z)) < 2 ||
                        (uint32_t)(gridDistance =
                                       GetClearGridDistance(self, (self->rotation.heading + ANGLE_90) & ANGLE_MASK,
                                                            target->position.components.x.parts.units,
                                                            target->position.components.z.parts.units)) < 2 ||
                        (uint32_t)(gridDistance =
                                       GetClearGridDistance(self, (self->rotation.heading - ANGLE_90) & ANGLE_MASK,
                                                            target->position.components.x.parts.units,
                                                            target->position.components.z.parts.units)) < 2) {
                        self->step = 7;
                        ENTITY_RESET_PHASE(self);
                        data->actionData.actionAndPhase = 0;
                        data->target = (uint8_t *)target;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

/* 0x800EE79C */
void Quailbon_PlayIdleAnimation(Actor *self, QuailbonData *data)
{
    if ((uint8_t)data->actionData.bytes.actionPhase == 0) {
        data->actionData.bytes.actionPhase++;
        self->animation = 0;
    }
}

/* 0x800EE828 */
void Quailbon_PlayMoveAnimation(Actor *self, QuailbonData *data)
{
    if ((uint8_t)data->actionData.bytes.actionPhase == 0) {
        data->actionData.bytes.actionPhase++;
        self->animation = 1;
    }
}

/* 0x800EF9AC */
uint32_t Quailbon_IsAlignedToGrid(Actor *self)
{
    uint32_t aligned;
    int xInCell;
    int zInCell;
    aligned = 1;
    xInCell = self->position.components.x.parts.units;
    zInCell = self->position.components.z.parts.units;
    xInCell += 512;
    zInCell &= 0x3ff;
    xInCell &= 0x3ff;
    if ((zInCell < 992 && zInCell > 32) || (xInCell < 992 && xInCell > 32)) {
        aligned = 0;
    }
    return aligned;
}

/* 0x800EF9EC */
void Quailbon_AlignToGrid(Actor *self)
{
    unsigned int inCell;
    if ((self->rotation.heading & 0x400) != 0) {
        inCell = self->position.components.z.parts.units & 0x3ff;
        if (inCell > 512 && inCell < 992) {
            self->position.components.z.parts.units -= inCell - 992;
        }
        if (inCell < 512 && inCell > 32) {
            self->position.components.z.parts.units += 32 - inCell;
            return;
        }
    } else {
        inCell = (self->position.components.x.parts.units + 512) & 0x3ff;
        if (inCell > 512 && inCell < 992) {
            self->position.components.x.parts.units -= inCell - 992;
        }
        if (inCell < 512 && inCell > 32) {
            self->position.components.x.parts.units += 32 - inCell;
        }
    }
}

/* 0x800EF658 */
void Quailbon_MoveAndUpdateCell(Actor *self, uint32_t unusedA, uint32_t unusedB, int speed)
{
    QuailbonData *data = QUAILBON_DATA(self);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, speed);
    data->cellColumn = (self->position.components.x.parts.units + 3072) >> 10;
    data->cellRow = (self->position.components.z.parts.units + 3584) >> 10;
}

/* 0x800EF6B8 */
int GetClearGridDistance(Actor *self, short heading, int x, int z)
{
    QuailbonData *data;
    int targetCellX;
    int targetCellZ;
    int i;
    int distance;
    data = QUAILBON_DATA(self);
    distance = -1;
    targetCellX = x + 3072;
    targetCellX >>= 10;
    targetCellZ = z + 3584;
    targetCellZ >>= 10;
    if ((heading & 0x400) != 0) {
        if (targetCellZ == data->cellRow) {
            i = data->cellColumn;
            if (targetCellX - i < 0) {
                distance = i;
                distance -= targetCellX;
            } else {
                distance = targetCellX;
                distance -= i;
            }
            if ((heading & 0x800) != 0) {
                if (targetCellX < i) {
                    return -1;
                }
                while (i <= targetCellX) {
                    if (g_quailbonGrid[i + targetCellZ * 7] != 0) {
                        distance = -1;
                        break;
                    }
                    i++;
                }
            } else {
                if (i < targetCellX) {
                    return -1;
                }
                while (i >= targetCellX) {
                    if (g_quailbonGrid[i + targetCellZ * 7] != 0) {
                        distance = -1;
                        break;
                    }
                    i--;
                }
            }
        }
    } else if (targetCellX == data->cellColumn) {
        i = data->cellRow;
        if (targetCellZ - i < 0) {
            distance = i;
            distance -= targetCellZ;
        } else {
            distance = targetCellZ;
            distance -= i;
        }
        if ((heading & 0x800) != 0) {
            if (targetCellZ < i) {
                return -1;
            }
            while (i <= targetCellZ) {
                if (g_quailbonGrid[i * 7 + targetCellX] != 0) {
                    distance = -1;
                    break;
                }
                i++;
            }
        } else {
            if (i < targetCellZ) {
                return -1;
            }
            while (i >= targetCellZ) {
                if (g_quailbonGrid[i * 7 + targetCellX] != 0) {
                    distance = -1;
                    break;
                }
                i--;
            }
        }
    }
    return distance;
}

/* 0x800EF5F4 */
void Quailbon_AccelerateAndMove(Actor *self, uint32_t unusedA, uint32_t unusedB, int targetSpeed)
{
    int speed = self->velocity.z;
    if (targetSpeed < 0) {
        if (speed > targetSpeed) {
            speed += targetSpeed >> 3;
        }
        if (speed < targetSpeed) {
            speed = targetSpeed;
        }
    } else {
        if (speed < targetSpeed) {
            speed += targetSpeed >> 3;
        }
        if (speed > targetSpeed) {
            speed = targetSpeed;
        }
    }
    self->velocity.z = speed;
    Quailbon_MoveAndUpdateCell(self, unusedA, unusedB, speed);
}

/* 0x800ED8CC */
uint32_t Quailbon_RealignIfTargetLost(Actor *self, EntityBody *target)
{
    uint32_t entered;
    entered = 0;
    if ((target->flags & 1) == 0 || target->spawn.values.spawnValue != 0) {
        self->step = 10;
        ENTITY_RESET_PHASE(self);
        entered = 1;
    }
    return entered;
}

/* 0x800EEC78 */
uint32_t Quailbon_TurnAimToward(Actor *self, uint32_t heading)
{
    int aim;
    QuailbonData *data = QUAILBON_DATA(self);
    int delta;
    uint32_t turning;
    turning = 0;
    delta = ShortestAngleDelta12(self->rotation.heading, heading);
    delta -= data->aimAngle;
    aim = (uint16_t)data->aimAngle;
    if (delta >= 0) {
        if (delta > 64) {
            data->aimAngle = aim + 64;
            turning = 1;
            goto done;
        }
    } else if (delta < -64) {
        data->aimAngle = aim - 64;
        turning = 1;
        goto done;
    }
    data->aimAngle = aim + delta;
done:
    return turning;
}

/* 0x800EF1A0 */
int Quailbon_FindPathDirection(void *self, int x, int y)
{
    int depth;
    int direction;
    for (depth = 0; depth < 8; depth++) {
        direction = Quailbon_SearchGridPath(x, y - 1, depth, 1);
        if (direction != 0) {
            if (direction > 0) {
                direction = 1;
            }
            if (direction < 0) {
                direction = -1;
            }
            break;
        }
        direction = Quailbon_SearchGridPath(x - 1, y, depth, 2);
        if (direction != 0) {
            if (direction > 0) {
                direction = 2;
            }
            if (direction < 0) {
                direction = -2;
            }
            break;
        }
        direction = Quailbon_SearchGridPath(x, y + 1, depth, 3);
        if (direction != 0) {
            if (direction > 0) {
                direction = 3;
            }
            if (direction < 0) {
                direction = -3;
            }
            break;
        }
        direction = Quailbon_SearchGridPath(x + 1, y, depth, 4);
        if (direction != 0) {
            if (direction > 0) {
                direction = 4;
            }
            if (direction < 0) {
                direction = -4;
            }
            break;
        }
    }
    g_quailbonPathDepth = depth;
    return direction;
}

/* 0x800EF4A8 */
uint32_t Quailbon_HeadTowardCell(Actor *self, int cellX, int cellZ)
{
    int direction;
    uint32_t moving;
    QuailbonData *data = QUAILBON_DATA(self);
    moving = 0;
    if (cellX == g_quailbonTargetCellX && cellZ == g_quailbonTargetCellZ) {
        return 0xffffffff;
    }
    direction = Quailbon_FindPathDirection(self, cellX, cellZ);
    if (direction == 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
        return 0;
    }
    if (direction < 0) {
        if ((data->status & QUAILBON_BUSY) != 0) {
            self->step = 0;
            ENTITY_RESET_PHASE(self);
        } else {
            self->step = 2;
            data->actionData.actionAndPhase = 0;
            ENTITY_RESET_PHASE(self);
        }
        direction = -direction;
    } else {
        moving = 1;
    }
    direction--;
    data->goalHeading = direction << 10;
    return moving;
}

/* 0x800EDEEC */
void Quailbon_WaitForBombLaunch(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    QuailbonData *data = QUAILBON_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x20;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
        case 1:
            if ((data->status & QUAILBON_BUSY) == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EDF50 */
void Quailbon_FireArmGuns(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    QuailbonData *data = QUAILBON_DATA(self);
    SceneObject *shot;
    int value;
    PaddedShortVector muzzleSpot;
    PaddedShortVector muzzle;
    /* Dead code - this stack space is never used. */
    uint8_t unusedAfter[8];
    switch (self->phase) {
        case 0:
            data->status = 0x20;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->animation = 11;
            self->acceleration.x = 0;
            self->acceleration.z = 0;
            self->headTurnData.aimPitch = 0;
            data->burstCounter = 0;
            self->headPitchData.targetCell = (g_quailbonTargetCellX << 8) + g_quailbonTargetCellZ;
            return;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_PHASE(self, 2);
                data->stepTimer = 20;
                return;
            }
            break;
        case 2:
            Quailbon_AimAtPlayer(self);
            Quailbon_TurnAimToward(self, GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
            data->stepTimer--;
            if (data->stepTimer == 0) {
                ENTITY_START_PHASE(self, 3);
                self->animation = 12;
                data->stepTimer = 60;
                data->status &= ~QUAILBON_HOLD_ANIMATION;
                return;
            }
            break;
        case 3:
            Quailbon_AimAtPlayer(self);
            Quailbon_TurnAimToward(self, GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
            value = data->burstCounter--;
            if (IsOffScreenAndFar(&self->position.coordinates, 0) != 0) {
                if ((value & 1) != 0) {
                    goto skip;
                }
                value >>= 1;
            }
            if ((value & 1) == 0) {
                muzzleSpot.x = 0;
                muzzleSpot.y = 360;
                muzzleSpot.z = 16;
                if ((value & 4) != 0) {
                    muzzleSpot.z = 56;
                }
                if ((value & 2) != 0) {
                    TransformPointByModelPart(self, 3, &muzzleSpot, &muzzle);
                } else {
                    TransformPointByModelPart(self, 4, &muzzleSpot, &muzzle);
                }
                shot = CreateStageObject();
                if (shot != 0) {
                    shot->flags = 1;
                    shot->type = 9;
                    shot->variant = 0x85;
                    shot->spawnFlags |= 2;
                    shot->position.components.x.parts.units = muzzle.x;
                    shot->position.components.y.parts.units = muzzle.y;
                    shot->position.components.z.parts.units = muzzle.z;
                    COPY_FACING(shot->rotation, self->rotation);
                    shot->rotation.pitch += self->headTurnData.aimPitch;
                    shot->rotation.heading += data->aimAngle;
                    if ((value & 2) != 0) {
                        shot->rotation.heading += self->acceleration.x;
                    } else {
                        shot->rotation.heading += self->acceleration.z;
                    }
                    value = rand();
                    shot->rotation.pitch += (value & 0x7f) - 64;
                    value = rand();
                    shot->spawn.values.spawnValue = 30;
                    shot->spawn.values.spawnValue2 = 10;
                    shot->rotation.heading += (value & 0x7f) - 64;
                }
            }
        skip:
            data->stepTimer--;
            if (data->stepTimer == 0) {
                if (self->headPitchData.targetCell == g_quailbonTargetCellX * 256 + g_quailbonTargetCellZ) {
                    ENTITY_START_PHASE(self, 2);
                    self->animation = 12;
                    data->stepTimer = 20;
                    data->status |= QUAILBON_HOLD_ANIMATION;
                } else {
                    ENTITY_START_PHASE(self, 4);
                    self->animation = 13;
                }
                return;
            }
            break;
        case 4:
            if ((signed char)self->animationStatus < 0 && Quailbon_TurnAimToward(self, self->rotation.heading) == 0) {
                self->step = 0;
                self->headTurnData.aimPitch = 0;
                self->acceleration.x = 0;
                self->acceleration.z = 0;
                ENTITY_RESET_PHASE(self);
                data->status &= ~QUAILBON_BUSY;
            }
    }
}

/* 0x800EF900 */
uint32_t Quailbon_CheckAdjacentCells(Actor *self)
{
    uint8_t *spots;
    int spotX;
    int spotZ;
    int dx;
    int cellX;
    int cellZ;
    int i;
    int idx;
    QuailbonData *data = QUAILBON_DATA(self);
    if ((data->status & QUAILBON_BUSY) != 0) {
        return 0;
    }
    idx = (signed char)self->spawn.settings.spawnSetting4;
    idx *= 16;
    if ((g_quailbonGridRow1Column3 & 1) == 0) {
        idx += 8;
    }
    i = 0;
    cellX = data->cellColumn;
    spots = (uint8_t *)g_quailbonTargetCells + idx;
    do {
        spotX = *spots++;
        spotZ = *spots++;
        dx = spotX - cellX < 0 ? cellX - spotX : spotX - cellX;
        cellZ = data->cellRow;
        if (dx + (spotZ - cellZ < 0 ? cellZ - spotZ : spotZ - cellZ) <= 2) {
            return 0;
        }
        i++;
    } while (i < 3);
    return 1;
}

/* 0x800EEA20 */
void Quailbon_LaunchRollingBomb(Actor *self, QuailbonData *data)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    int phase;
    SceneObject *shot;
    phase = (uint8_t)data->actionData.bytes.actionPhase;
    data->status |= QUAILBON_BUSY;
    switch (phase) {
        case 0:
            data->actionData.bytes.actionPhase++;
            self->animation = 5;
            PlaySoundAt(SOUND_QUAILBON_ROLLING_BOMB_START, &self->position.coordinates);
            return;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                data->actionData.bytes.actionPhase++;
                return;
            }
            break;
        case 2:
            if (Quailbon_TurnAimToward(self, GetHeadingTo(&((EntityBody *)data->target)->position.coordinates,
                                                          &self->position.coordinates)) == 0) {
                data->actionData.bytes.actionPhase++;
                self->animation = 6;
                return;
            }
            break;
        case 3:
            Quailbon_TurnAimToward(
                self, GetHeadingTo(&((EntityBody *)data->target)->position.coordinates, &self->position.coordinates));
            if ((signed char)self->animationStatus < 0) {
                PlaySoundAt(0x1bd, &self->position.coordinates);
                data->actionTimer = 10;
                data->actionData.bytes.actionPhase++;
                shot = CreateStageObject();
                if (shot != 0) {
                    shot->flags = 3;
                    shot->type = 0x16;
                    shot->spawnFlags |= 2;
                    COPY_FACING(shot->rotation, self->rotation);
                    shot->rotation.heading += data->aimAngle;
                    ROLLING_BOMB_DATA(shot)->owner = (EntityBody *)self;
                    PlaySoundAt(SOUND_QUAILBON_LAUNCH_BOMB, &self->position.coordinates);
                    return;
                }
            }
            break;
        case 4:
            data->actionTimer--;
            if (data->actionTimer == 0) {
                data->actionData.bytes.actionPhase++;
                self->animation = 7;
                PlaySoundAt(0x1b6, &self->position.coordinates);
                return;
            }
            break;
        case 5:
            if ((signed char)self->animationStatus < 0 && Quailbon_TurnAimToward(self, self->rotation.heading) == 0) {
                switch (self->step) {
                    case 1:
                        data->actionData.actionAndPhase = 2;
                        break;
                    case 4:
                        data->actionData.actionAndPhase = 3;
                        break;
                    case 0:
                    default:
                        data->actionData.actionAndPhase = 1;
                        break;
                }
                data->status &= ~QUAILBON_BUSY;
                return;
            }
    }
}

/* 0x800EC85C */
void Quailbon_RunStep(Actor *self)
{
    QuailbonData *data = QUAILBON_DATA(self);
    int damageResult;
    self->tint = ENTITY_TINT_NORMAL;
    data->cellIndex = data->cellRow * 7 + data->cellColumn;
    if ((data->status & 2) == 0) {
        damageResult = Quailbon_TakeDamage(self);
        if (damageResult < 0) {
            ENTITY_START_STATE(self, 2);
            g_quailbonGrid[data->cellColumn + data->cellRow * 7] |=
                0x80 >> (signed char)self->spawn.settings.spawnSetting4;
            Quailbon_ExplodeAndReleaseBirdbot(self);
            return;
        }
    }
    g_quailbonSteps[self->step](self);
    g_quailbonGrid[data->cellColumn + data->cellRow * 7] |= 0x80 >> (signed char)self->spawn.settings.spawnSetting4;
}

/* 0x800EC3D8 */
void UpdateQuailbon(Actor *self)
{
    PaddedShortVector armSpot;
    PaddedShortVector arm3Point;
    PaddedShortVector arm4Point;
    QuailbonData *data = QUAILBON_DATA(self);
    EntityStats *stats;
    EntityBody *carried;
    void *bodyPosition;
    int noLockOn;
    PartAngles *aimPose;
    PartAngles *arm3Pose;
    PartAngles *arm4Pose;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_quailbonGrid[data->cellColumn + data->cellRow * 7] &= ~(0x80 >> (signed char)self->spawn.settings.spawnSetting4);
    if (data->target != 0) {
        g_quailbonTargetCellX = (((EntityBody *)data->target)->position.components.x.parts.units + 3072) >> 10;
        g_quailbonTargetCellZ = (((EntityBody *)data->target)->position.components.z.parts.units + 3584) >> 10;
    }
    g_quailbonStates[self->state](self);
    g_quailbonActions[data->actionData.bytes.action](self, data);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((data->status & QUAILBON_HOLD_ANIMATION) == 0) {
            if (self->animation == self->previousAnimation) {
                StepPrimaryAnimation(self);
            } else {
                SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
            }
            aimPose = &g_pose.parts[1];
            arm3Pose = &g_pose.parts[3];
            arm4Pose = &g_pose.parts[4];
            aimPose->heading += data->aimAngle;
            arm3Pose->pitch += self->headTurnData.aimPitch;
            arm4Pose->pitch += self->headTurnData.aimPitch;
            arm3Pose->roll += self->acceleration.x;
            arm4Pose->roll += self->acceleration.z;
            UpdateAnimationRootTransform(self);
        }
        stats = g_entityStats[self->type];
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((data->status & QUAILBON_NO_BODY_HIT) == 0) {
            noLockOn = (data->status >> 7) * HIT_NO_LOCK_ON;
            bodyPosition = GetModelPartPosition(self, 1);
            AddHitSphere(bodyPosition, &data->hit,
                         (uint32_t)self->index << 24 | ((HIT_CLASS_ENEMY | HIT_ATTACK | noLockOn) & 0x00ffffffu) |
                             (stats->hitStrength << 9) | stats->stunDamage >> 2,
                         stats->contactDamage | HIT_BODY);
        }
        if ((data->status & QUAILBON_CARRYING) != 0) {
            carried = (EntityBody *)data->target;
            carried->rotation.heading = self->rotation.heading;
            armSpot.x = 0;
            armSpot.y = 320;
            armSpot.z = 64;
            TransformPointByModelPart(self, 3, &armSpot, &arm3Point);
            armSpot.y = 320;
            armSpot.z = 64;
            TransformPointByModelPart(self, 4, &armSpot, &arm4Point);
            carried->position.components.x.parts.units = (arm3Point.x + arm4Point.x) >> 1;
            carried->position.components.y.parts.units = (arm3Point.y + arm4Point.y) >> 1;
            carried->position.components.z.parts.units = (arm3Point.z + arm4Point.z) >> 1;
        }
        AddShadow((struct EntityBody *)self, 384, 256, 0);
    }
}
