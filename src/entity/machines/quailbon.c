#include "actor_animation_status.h"
#include "angles.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "life_and_energy.h"
#include "machine_functions.h"
#include "menu_data.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "pose.h"
#include "position_math_functions.h"
#include "quailbon.h"
#include "quailbon_path.h"
#include "quailbon_target_cells.h"
#include "random.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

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

/* 0x800EC74C */
void Quailbon_Init(Actor *self)
{
    EntityStats *stats;
    int attached;
    int life;
    QuailbonData *data = QUAILBON_DATA(self);
    attached = AttachEntityModelVariant(self, &g_quailbonModelVariants[self->subtype]);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->scale.x = 768;
    self->scale.y = 768;
    self->scale.z = 768;
    self->animation = 0;
    self->acceleration.x = 0;
    self->acceleration.z = 0;
    self->headTurnData.aimPitch = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 0;
    stats = EntityStatsOf(self->type);
    life = (uint8_t)stats->life;
    self->collisionShape = &g_quailbonCollisionShape;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->goalHeading = self->rotation.heading;
    if (self->variant != 0) {
        ENTITY_START_STATE(self, 1);
    } else {
        ENTITY_START_STATE(self, 0x801);
    }
    MarkEntityCell(self->index, 0);
}

/* 0x800EF56C */
int Quailbon_AimTowardCell(Actor *self, int cellX, int cellZ)
{
    int reachable;
    int direction;
    QuailbonData *data = QUAILBON_DATA(self);
    reachable = 0;
    if (cellX == g_quailbonTargetCellX && cellZ == g_quailbonTargetCellZ) {
        return -1;
    }
    direction = Quailbon_FindPathDirection(self, cellX, cellZ);
    if (direction == 0) {
        return 0;
    }
    if (direction < 0) {
        direction = -direction;
    } else {
        reachable = 1;
    }
    direction--;
    data->goalHeading = direction << 10;
    return reachable;
}

/* 0x800EDCA4 */
void Quailbon_DashAcrossGrid(Actor *self)
{
    EntityPosition ahead;
    int cellIndex;
    short speed;
    QuailbonData *data = QUAILBON_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->animation = 2;
            data->actionData.actionAndPhase = 0;
            data->cellIndex = data->cellRow * 7 + data->cellColumn;
            data->stepTimer <<= 10;
            return;
        case 1:
            if ((signed char)self->animationStatus >= 0) {
                return;
            }
            ENTITY_START_PHASE(self, 2);
            self->animation = 3;
            self->velocity.z = -1024;
            data->status |= QUAILBON_BUSY;
            PlaySoundAt(SOUND_QUAILBON_DASH, &self->position.coordinates);
        case 2:
            Quailbon_AccelerateAndMove(self, 0, 0, -1024);
            data->stepTimer += self->velocity.z >> 4;
            cellIndex = data->cellColumn + data->cellRow * 7;
            if (data->cellIndex != cellIndex && g_quailbonGrid[cellIndex] != 0) {
                speed = -self->velocity.z;
                self->velocity.z = speed;
                Quailbon_MoveAndUpdateCell(self, 0, 0, speed);
            } else {
                if (Quailbon_IsAlignedToGrid(self) == 0) {
                    return;
                }
                data->cellIndex = data->cellRow * 7 + data->cellColumn;
                ahead = self->position.coordinates;
                MovePositionAtHeading(&ahead, self->rotation.heading, 0, 0, -16384);
                cellIndex = (ahead.x.parts.units + 3072) >> 10;
                if (IsGridCellBlocked(cellIndex, (ahead.z.parts.units + 3584) >> 10) == 0 && data->stepTimer > 0) {
                    return;
                }
            }
            ENTITY_START_PHASE(self, 3);
            self->animation = 4;
            data->status &= ~QUAILBON_BUSY;
            return;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                self->step = 10;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800FA06C */
CollisionShape g_quailbonCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800FA078 */
uint8_t g_quailbonModelVariants[4] = {
    0,
    1,
    2,
    0,
};

/* 0x800EECF4 */
void Quailbon_ExplodeAndReleaseBirdbot(Actor *self)
{
    QuailbonData *data = QUAILBON_DATA(self);
    Model *debris;
    Actor *pilot;
    self->tint = ENTITY_TINT_FLASH;
    switch (self->step) {
        case 0:
            data->status = 1;
            self->animation = 15;
            self->step++;
            break;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                self->step++;
                self->animation = 16;
                PlaySoundAt(0x1c0, &self->position.coordinates);
            }
            break;
        case 2:
            self->step++;
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            data->stepTimer = 40;
            debris = CreateCommonModel();
            if (debris != 0) {
                debris->flags = 1;
                debris->type = 8;
                debris->variant = 0;
                debris->spawnFlags |= 2;
                debris->position.components.x.parts.units = self->position.components.x.parts.units;
                debris->position.components.y.parts.units = self->position.components.y.parts.units - 256;
                debris->position.components.z.parts.units = self->position.components.z.parts.units;
                debris->spawn.values.spawnValue = 128;
                debris->spawn.values.spawnValue2 = data->stepTimer;
            }
            g_quailbonGrid[data->cellColumn + data->cellRow * 7] |=
                0x80 >> (signed char)self->spawn.settings.spawnSetting4;
        case 3:
            if (data->stepTimer & 1) {
                self->tint = 0x4214;
            }
            if (data->stepTimer == 20) {
                data->status |= QUAILBON_NO_LOCK_ON;
            }
            if (--data->stepTimer == 0) {
                CountEnemyDefeat();
                DropPickups(&self->position.coordinates, g_entityStats[self->type]->dropTable);
                pilot = CreateActor();
                if (pilot != 0) {
                    pilot->flags = 3;
                    pilot->type = 0x2d;
                    pilot->subtype = 0;
                    pilot->variant = 0;
                    pilot->spawn.settings.spawnSetting = self->variant + 1;
                    pilot->position.coordinates = self->position.coordinates;
                    COPY_FACING(pilot->rotation, self->rotation);
                }
                RemoveActor(self);
                return;
            }
            g_quailbonGrid[data->cellColumn + data->cellRow * 7] |=
                0x80 >> (signed char)self->spawn.settings.spawnSetting4;
    }
}

/* 0x800EE51C */
void Quailbon_DecideAttackRange(Actor *self, QuailbonData *data)
{
    int result;
    uint8_t *target;
    result = Quailbon_FindReachableTarget(self, data);
    if (result != 0) {
        return;
    }
    target = data->target;
    if ((data->status & QUAILBON_BUSY) == 0 &&
        (g_quailbonGrid[g_quailbonTargetCellX + g_quailbonTargetCellZ * 7] & 3) == 0) {
        result = GetEntityDistance((struct EntityBody *)self, (struct EntityBody *)target);
        if (result <= 768) {
            data->actionData.actionAndPhase = 4;
            return;
        }
        if (self->variant != 0 && result < 1280) {
            result = Quailbon_IsAlignedToGrid(self);
            if (result != 0) {
                data->actionData.actionAndPhase = 5;
                self->step = 11;
                ENTITY_RESET_PHASE(self);
            }
        }
    }
}

/* 0x800EEFC4 */
uint32_t Quailbon_TakeDamage(Actor *self)
{
    uint32_t hit;
    int value;
    Actor *target;
    int damage;
    int damageAmount;
    QuailbonData *data = QUAILBON_DATA(self);
    hit = data->hit.flags;
    if (self->turnSpeed != 0) {
        self->turnSpeed--;
    }
    damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        if (self->turnSpeed == 0) {
            self->turnSpeed = 90;
            PlaySoundAt(SOUND_QUAILBON_HURT, &self->position.coordinates);
        }
        if ((data->status & QUAILBON_CARRYING) != 0) {
            target = (Actor *)data->target;
            target->velocity.x = 0;
            target->velocity.y = 0;
            target->velocity.z = 0;
            target->spawn.settings.spawnSetting = 2;
            data->status &= ~QUAILBON_CARRYING;
        }
        self->tint = ENTITY_TINT_FLASH;
        damageAmount = damage;
        if ((hit & 0x7480000) != 0) {
            self->step = 6;
            ENTITY_RESET_PHASE(self);
            data->actionData.actionAndPhase = 0;
        }
        if ((hit & (HIT_FROM_PLAYER | HIT_HEAVY)) != 0 && data->target == 0) {
            data->target = (uint8_t *)&g_player;
        }
        value = AddEntityLife(self, -damageAmount);
        if (value != 0) {
            self->step = 6;
            ENTITY_RESET_PHASE(self);
            data->actionData.actionAndPhase = 0;
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x800EF464 */
int IsGridCellBlocked(int cellX, int cellZ)
{
    if (cellX < 0 || cellX > 6 || cellZ < 0 || cellZ > 6) {
        return 1;
    }
    return g_quailbonGrid[cellX + cellZ * 7] != 0;
}

/* 0x800EF2D8 */
int Quailbon_SearchGridPath(int cellX, int cellZ, int depth, int cameFrom)
{
    int occupants;
    int nextDepth;
    int found;
    int direction;
    direction = 0;
    if (depth != 0) {
        nextDepth = IsGridCellBlocked(cellX, cellZ);
        if (nextDepth != 0) {
            return 0;
        }
        nextDepth = depth - 1;
        if (cameFrom != 3 && (found = Quailbon_SearchGridPath(cellX, cellZ - 1, nextDepth, 1), found != 0)) {
            return 1;
        }
        if (cameFrom != 4 && (found = Quailbon_SearchGridPath(cellX - 1, cellZ, nextDepth, 2), found != 0)) {
            return 2;
        }
        if (cameFrom != 1 && (found = Quailbon_SearchGridPath(cellX, cellZ + 1, nextDepth, 3), found != 0)) {
            return 3;
        }
        if (cameFrom != 2 && (nextDepth = Quailbon_SearchGridPath(cellX + 1, cellZ, nextDepth, 4), nextDepth != 0)) {
            return 4;
        }
    } else {
        if (cellX < 0 || cellX > 6 || cellZ < 0 || cellZ > 6) {
            return 0;
        }
        if (cellX == g_quailbonTargetCellX && cellZ == g_quailbonTargetCellZ) {
            direction = cameFrom;
            occupants = g_quailbonGrid[cellX + cellZ * 7];
            if ((occupants & 3) != 0) {
                direction = -direction;
            } else if (occupants != 0) {
                direction = 0;
            }
        }
    }
    return direction;
}

/* 0x800EC978 */
void Quailbon_WaitAndPickNextCell(Actor *self)
{
    int value;
    int heading;
    QuailbonData *data = QUAILBON_DATA(self);
    if (self->phase == 0) {
        value = Quailbon_TargetPlayer(self);
        if (value != 0) {
            return;
        }
        data->status &= QUAILBON_BUSY;
        ENTITY_START_PHASE(self, 1);
        self->tint = ENTITY_TINT_NORMAL;
        self->velocity.z = 0;
        self->acceleration.x = 0;
        self->acceleration.z = 0;
        self->headTurnData.aimPitch = 0;
        data->stepTimer = 5;
        data->goalHeading = -1;
        Quailbon_AccelerateAndMove(self, 0, 0, 0);
        data->cellIndex = data->cellRow * 7 + data->cellColumn;
        if ((data->status & QUAILBON_BUSY) == 0) {
            data->actionData.actionAndPhase = 1;
        }
    }
    value = data->goalHeading;
    if (value >= 0) {
        TurnEntityToward((struct EntityBody *)self, value, 64);
    }
    data->stepTimer--;
    if (data->stepTimer == 0 && (value = Quailbon_TargetPlayer(self), value == 0)) {
        value = Quailbon_HeadTowardCell(self, data->cellColumn, data->cellRow);
        if (value < 0) {
            data->stepTimer = 16;
            heading = GetHeadingTo(&((EntityBody *)data->target)->position.coordinates, &self->position.coordinates);
            data->goalHeading = ((short)heading + 512) & 0xc00;
        } else {
            if (value > 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            } else {
                data->stepTimer = 16;
            }
        }
        Quailbon_DecideAttackRange(self, data);
    }
}

/* 0x800ECAF0 */
void Quailbon_MoveAcrossGrid(Actor *self)
{
    QuailbonData *data = QUAILBON_DATA(self);
    int value;
    switch (self->phase) {
        case 0:
            value = data->status & QUAILBON_BUSY;
            data->status = value;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->velocity.z = 0;
            if ((data->status & QUAILBON_BUSY) == 0) {
                data->actionData.actionAndPhase = 2;
            }
        case 1:
            if (TurnEntityToward((struct EntityBody *)self, data->goalHeading, 64) != 0) {
                break;
            }
            self->velocity.z = 0;
            self->phase++;
        case 2:
            Quailbon_AccelerateAndMove(self, 0, 0, -512);
            value = data->cellColumn + data->cellRow * 7;
            if (data->cellIndex != value) {
                if (g_quailbonGrid[value] != 0) {
                    self->velocity.z = -self->velocity.z;
                    Quailbon_MoveAndUpdateCell(self, 0, 0, self->velocity.z);
                    ENTITY_START_PHASE(self, 1);
                    data->goalHeading ^= ANGLE_180;
                    data->cellIndex = value;
                    return;
                }
                value = Quailbon_AimTowardCell(self, data->cellColumn, data->cellRow);
                if (value > 0) {
                    if ((data->goalHeading ^ self->rotation.heading) & 0x400) {
                        self->phase = 3;
                        data->cellIndex = data->cellColumn + data->cellRow * 7;
                    }
                    return;
                }
                data->goalHeading = value;
                data->cellIndex = data->cellColumn + data->cellRow * 7;
            }
            if (Quailbon_IsAlignedToGrid(self) == 0) {
                break;
            }
            if (Quailbon_TargetPlayer(self) != 0) {
                return;
            }
            value = Quailbon_HeadTowardCell(self, data->cellColumn, data->cellRow);
            if (value == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                data->target = (uint8_t *)&g_player;
                break;
            }
            if (value < 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                data->target = (uint8_t *)&g_player;
                break;
            }
            if (g_quailbonPathDepth < 4) {
                if (data->status & QUAILBON_BUSY) {
                    self->step = 0;
                } else {
                    self->step = 3;
                    data->actionData.actionAndPhase = 0;
                }
                ENTITY_RESET_PHASE(self);
                break;
            }
            self->phase = 1;
            data->cellIndex = data->cellColumn + data->cellRow * 7;
            break;
        case 3:
            if (self->subPhase == 0) {
                self->subPhase++;
                self->velocity.z = -512;
                data->stepTimer = 24;
            }
            Quailbon_AccelerateAndMove(self, 0, 0, -512);
            TurnEntityToward((struct EntityBody *)self, data->goalHeading, 40);
            if (--data->stepTimer == 0) {
                self->phase = 2;
                self->subPhase = 0;
                self->rotation.heading = data->goalHeading;
                Quailbon_AlignToGrid(self);
            }
            Quailbon_FindReachableTarget(self, data);
            return;
    }
    Quailbon_DecideAttackRange(self, data);
}

/* 0x800ED908 */
void Quailbon_MoveToPatrolCell(Actor *self)
{
    int targetZIndex;
    QuailbonData *data;
    int result;
    data = (QuailbonData *)&self->data;
    result = (signed char)self->spawn.settings.spawnSetting4;
    result *= 16;
    if ((g_quailbonGridRow1Column3 & 1) == 0) {
        result += 8;
    }
    result += (data->triedCells & 3) * 2;
    targetZIndex = result + 1;
    g_quailbonTargetCellX = ((uint8_t *)g_quailbonTargetCells)[result];
    g_quailbonTargetCellZ = ((uint8_t *)g_quailbonTargetCells)[targetZIndex];
    switch (self->phase) {
        case 0:
            data->status = 0;
            Quailbon_AccelerateAndMove(self, 0, 0, 0);
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->velocity.z = 0;
            data->actionData.actionAndPhase = 2;
            data->cellIndex = (signed char)data->cellRow * 7 + (signed char)data->cellColumn;
        case 1:
            result = Quailbon_AimTowardCell(self, (signed char)data->cellColumn, (signed char)data->cellRow);
            if (result == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            if (result < 0) {
                data->triedCells++;
                return;
            }
            self->phase = 2;
        case 2:
            if (TurnEntityToward((struct EntityBody *)self, data->goalHeading, 64) != 0) {
                self->velocity.z = 0;
                return;
            }
            self->phase++;
        case 3:
            if (Quailbon_FindReachableTarget(self, data) != 0) {
                break;
            }
            Quailbon_AccelerateAndMove(self, 0, 0, -512);
            result = (signed char)data->cellColumn + (signed char)data->cellRow * 7;
            if (data->cellIndex != result) {
                if (g_quailbonGrid[result] != 0) {
                    self->velocity.z = -self->velocity.z;
                    Quailbon_MoveAndUpdateCell(self, 0, 0, self->velocity.z);
                    ENTITY_START_PHASE(self, 2);
                    data->goalHeading ^= ANGLE_180;
                    data->cellIndex = result;
                    return;
                }
                result = data->goalHeading;
                if (Quailbon_AimTowardCell(self, (signed char)data->cellColumn, (signed char)data->cellRow) > 0) {
                    if ((short)((data->goalHeading ^ self->rotation.heading) & 0x400) == 0) {
                        break;
                    }
                    self->phase = 4;
                    data->cellIndex = (signed char)data->cellRow * 7 + (signed char)data->cellColumn;
                    return;
                }
                data->goalHeading = result;
                data->cellIndex = (signed char)data->cellRow * 7 + (signed char)data->cellColumn;
            }
            if (Quailbon_IsAlignedToGrid(self) == 0) {
                break;
            }
            {
                EntityBody *player = &g_playerEntity;
                result = GetClearGridDistance(self, self->rotation.heading, player->position.components.x.parts.units,
                                              player->position.components.z.parts.units);
            }
            if (result > 0) {
                self->step = 9;
                ENTITY_RESET_PHASE(self);
                data->stepTimer = result;
                return;
            }
            result = Quailbon_AimTowardCell(self, (signed char)data->cellColumn, (signed char)data->cellRow);
            if (result == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            if (result < 0) {
                self->phase = 2;
                data->triedCells++;
                return;
            }
            self->phase = 2;
            data->cellIndex = (signed char)data->cellRow * 7 + (signed char)data->cellColumn;
            return;
        case 4:
            if (self->subPhase == 0) {
                self->subPhase++;
                self->velocity.z = -512;
                data->stepTimer = 24;
            }
            Quailbon_AccelerateAndMove(self, 0, 0, -512);
            TurnEntityToward((struct EntityBody *)self, data->goalHeading, 40);
            if (--data->stepTimer == 0) {
                self->phase = 3;
                self->subPhase = 0;
                self->rotation.heading = data->goalHeading;
                Quailbon_AlignToGrid(self);
            }
            Quailbon_FindReachableTarget(self, data);
            break;
    }
}

/* 0x800ED0C4 */
void Quailbon_FastMoveAcrossGrid(Actor *self)
{
    QuailbonData *data = QUAILBON_DATA(self);
    int value;
    int cell;
    switch (self->phase) {
        case 0:
            data->target = (uint8_t *)&g_player;
            value = data->status & QUAILBON_BUSY;
            data->status = value;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->velocity.z = 0;
            data->cellIndex = data->cellColumn + data->cellRow * 7;
            if ((data->status & QUAILBON_BUSY) == 0) {
                data->actionData.actionAndPhase = 3;
            }
        case 1:
            if (TurnEntityToward((struct EntityBody *)self, data->goalHeading, 64) != 0) {
                self->velocity.z = 0;
                break;
            }
            self->phase++;
        case 2:
            Quailbon_AccelerateAndMove(self, 0, 0, -768);
            cell = data->cellColumn + data->cellRow * 7;
            if (data->cellIndex != cell) {
                if (g_quailbonGrid[cell] != 0) {
                    self->velocity.z = -self->velocity.z;
                    Quailbon_MoveAndUpdateCell(self, 0, 0, self->velocity.z);
                    ENTITY_START_PHASE(self, 1);
                    data->cellIndex = cell;
                    data->goalHeading ^= ANGLE_180;
                    break;
                }
                value = data->goalHeading;
                if (Quailbon_AimTowardCell(self, data->cellColumn, data->cellRow) > 0) {
                    if ((data->goalHeading ^ self->rotation.heading) & 0x400) {
                        self->phase = 3;
                        data->cellIndex = data->cellColumn + data->cellRow * 7;
                    }
                    return;
                }
                data->goalHeading = value;
                data->cellIndex = data->cellColumn + data->cellRow * 7;
            }
            if (Quailbon_IsAlignedToGrid(self) == 0) {
                break;
            }
            if (Quailbon_TargetPlayer(self) != 0) {
                return;
            }
            value = Quailbon_HeadTowardCell(self, data->cellColumn, data->cellRow);
            if (value == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                data->target = (uint8_t *)&g_player;
                break;
            }
            if (value < 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                data->target = (uint8_t *)&g_player;
                break;
            }
            if (g_quailbonPathDepth >= 4) {
                if (data->status & QUAILBON_BUSY) {
                    self->step = 0;
                } else {
                    self->step = 5;
                    data->actionData.actionAndPhase = 0;
                }
                ENTITY_RESET_PHASE(self);
                break;
            }
            self->phase = 1;
            data->cellIndex = data->cellColumn + data->cellRow * 7;
            break;
        case 3:
            if (self->subPhase == 0) {
                self->subPhase++;
                self->velocity.z = -768;
                data->stepTimer = 15;
            }
            Quailbon_AccelerateAndMove(self, 0, 0, -768);
            TurnEntityToward((struct EntityBody *)self, data->goalHeading, 64);
            if (--data->stepTimer == 0) {
                self->phase = 2;
                self->subPhase = 0;
                self->rotation.heading = data->goalHeading;
                Quailbon_AlignToGrid(self);
            }
            Quailbon_FindReachableTarget(self, data);
            return;
    }
    Quailbon_DecideAttackRange(self, data);
}

/* 0x800ED5B0 */
void Quailbon_PickUpAndTossTarget(Actor *self)
{
    EntityBody *target;
    QuailbonData *data;
    /* The heading to the target in phase 1, the number of tries in phase 4. */
    int value;
    data = QUAILBON_DATA(self);
    target = (EntityBody *)data->target;
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->animation = 0;
            self->velocity.z = 0;
        case 1:
            if (Quailbon_RealignIfTargetLost(self, target) == 0) {
                value = GetHeadingTo(&target->position.coordinates, &self->position.coordinates);
                if (TurnEntityToward((EntityBody *)self, value, 64) == 0) {
                    self->phase++;
                }
            }
            break;
        case 2:
            if (Quailbon_RealignIfTargetLost(self, target) == 0) {
                Quailbon_AccelerateAndMove(self, 0, 0, -512);
                if ((uint32_t)GetEntityDistance((EntityBody *)self, target) < 448) {
                    self->animation = 28;
                    self->phase++;
                    data->stepTimer = 5;
                }
            }
            break;
        case 3:
            if (--data->stepTimer == 0 && Quailbon_RealignIfTargetLost(self, target) == 0) {
                target->spawn.settings.spawnSetting = 1;
                self->phase++;
                data->status |= QUAILBON_CARRYING;
                PlaySoundAt(SOUND_QUAILBON_PICK_UP, &self->position.coordinates);
            }
            break;
        case 4:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                int cellX;
                int cellZ;
                EntityPosition landing;
                self->phase++;
                value = 0;
                do {
                    cellX = self->position.components.x.parts.units + 3072;
                    cellZ = self->position.components.z.parts.units + 3584;
                    cellX += (rand() & 0x7ff) + 1024;
                    cellZ -= (rand() & 0x7ff) + 1024;
                    cellX >>= 10;
                    cellZ >>= 10;
                    if (cellX > 6) {
                        cellX = 6;
                    }
                    if (cellZ < 0) {
                        cellZ = 0;
                    }
                    if (!(g_quailbonGrid[cellX + cellZ * 7] & 3)) {
                        break;
                    }
                } while (++value < 5);
                cellX <<= 10;
                cellZ <<= 10;
                cellX -= 2560;
                cellZ -= 3072;
                landing.x.parts.units = cellX;
                landing.z.parts.units = cellZ;
                landing.y.value = self->position.components.y.value;
                data->goalHeading = GetHeadingTo(&landing, &self->position.coordinates);
                target->velocity.z = -1632;
                target->velocity.x = 0;
                target->velocity.y = CalcArcSpeedY(&target->position.coordinates, &landing, 1632, 64, -1);
            }
            break;
        case 5:
            if (TurnEntityToward((EntityBody *)self, data->goalHeading, 64) == 0) {
                self->animation = 29;
                self->phase++;
                data->stepTimer = 8;
            }
            break;
        case 6:
            if (--data->stepTimer == 0) {
                target->spawn.settings.spawnSetting = 2;
                data->status &= ~QUAILBON_CARRYING;
                PlaySoundAt(SOUND_QUAILBON_PUT_DOWN, &self->position.coordinates);
            }
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->step = 10;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800ECE28 */
void Quailbon_TurnAndPrepareToFire(Actor *self)
{
    int result;
    QuailbonData *data = QUAILBON_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            self->animation = 1;
            *(uint16_t *)&data->actionData.bytes.action = 0;
            self->headPitchData.targetCell = ((uint16_t)g_quailbonTargetCellX << 8) + (uint16_t)g_quailbonTargetCellZ;
            self->pitchSpeed = 0;
        case 1:
            result = TurnEntityToward((struct EntityBody *)self, data->goalHeading, 64);
            if (result == 0) {
                self->animation = 21;
                self->phase++;
            }
            if (--self->pitchSpeed == -1) {
                self->pitchSpeed = 23;
                PlaySoundAt(SOUND_QUAILBON_TURN, &self->position.coordinates);
                return;
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 22;
                self->phase++;
                data->stepTimer = 40;
                PlaySoundAt(0x1c3, &self->position.coordinates);
                return;
            }
            break;
        case 3:
            if (--data->stepTimer == 0) {
                self->animation = 23;
                self->phase++;
                return;
            }
            break;
        case 4:
            if ((signed char)self->animationStatus < 0) {
                if (self->headPitchData.targetCell != g_quailbonTargetCellX * 256 + g_quailbonTargetCellZ) {
                    self->step = 0;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                data->actionData.actionAndPhase = 0;
                self->step = 12;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EE3D0 */
void Quailbon_RealignToGrid(Actor *self)
{
    int turnLeft;
    uint32_t aligned;
    uint32_t heading;
    int cellX;
    int cellZ;
    /* Only the whole-unit halves are set; the fraction halves keep whatever is on the stack. */
    EntityPosition cellCenter = {0}; /* original stack */
    QuailbonData *data = QUAILBON_DATA(self);
    switch (self->phase) {
        case 0:
            aligned = Quailbon_IsAlignedToGrid(self);
            if (aligned != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            data->status &= QUAILBON_BUSY;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            if ((data->status & QUAILBON_BUSY) == 0) {
                data->actionData.actionAndPhase = 2;
            }
            cellZ = self->position.components.z.parts.units;
            cellX = self->position.components.x.parts.units;
            cellZ += 512;
            cellCenter.x.parts.units = (cellX & -0x400) + 512;
            cellCenter.y.parts.units = self->position.components.y.parts.units;
            cellCenter.z.parts.units = cellZ & -0x400;
            heading = GetHeadingTo(&cellCenter, &self->position.coordinates);
            data->goalHeading = heading;
        case 1:
            turnLeft = TurnEntityToward((struct EntityBody *)self, data->goalHeading, 64);
            if (turnLeft != 0) {
                self->velocity.z = 0;
                return;
            }
            self->phase++;
            break;
        case 2:
            break;
        default:
            return;
    }
    aligned = Quailbon_IsAlignedToGrid(self);
    if (aligned != 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
        return;
    }
    Quailbon_AccelerateAndMove(self, 0, 0, -512);
}
