#include "angles.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "main_resource_slots.h"
#include "player_struct.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "spawn_group_queries.h"
#include "spawner_operations.h"
#include "struct_copies.h"
#include "world_functions.h"

typedef struct Distance2 {
    short dx;
    short dz;
} Distance2;

/* 0x80041BE8 */
int GetEntityDistance(EntityBody *a, EntityBody *b)
{
    ShortVector difference;
    difference.x = b->position.components.x.parts.units - a->position.components.x.parts.units;
    difference.y = b->position.components.y.parts.units - a->position.components.y.parts.units;
    difference.z = b->position.components.z.parts.units - a->position.components.z.parts.units;
    return SquareRoot0(difference.x * difference.x + difference.y * difference.y + difference.z * difference.z);
}

/* 0x80041C78 */
int GetDistance3D(const EntityPosition *from, const EntityPosition *to)
{
    ShortVector difference;
    difference.x = to->x.parts.units - from->x.parts.units;
    difference.y = to->y.parts.units - from->y.parts.units;
    difference.z = to->z.parts.units - from->z.parts.units;
    return SquareRoot0(difference.x * difference.x + difference.y * difference.y + difference.z * difference.z);
}

/* 0x80041D08 */
int GetDistance3DShort(ShortVector *a, ShortVector *b)
{
    ShortVector difference;
    difference.x = b->x - a->x;
    difference.y = b->y - a->y;
    difference.z = b->z - a->z;
    return SquareRoot0(difference.x * difference.x + difference.y * difference.y + difference.z * difference.z);
}

/* 0x80041D98 */
int GetDistanceXZ(const EntityPosition *from, const EntityPosition *to)
{
    ShortVector difference;
    difference.x = to->x.parts.units - from->x.parts.units;
    difference.z = to->z.parts.units - from->z.parts.units;
    return SquareRoot0(difference.x * difference.x + difference.z * difference.z);
}

/* 0x80041E00 */
int GetDistanceXZShort(const short *target, const short *from)
{
    ShortVector difference;
    difference.x = from[0] - target[0];
    difference.z = from[2] - target[2];
    return SquareRoot0(difference.x * difference.x + difference.z * difference.z);
}

/* 0x80041E68 */
int GetDistance2D(short *target, short *from)
{
    Distance2 difference;
    difference.dx = from[0] - target[0];
    difference.dz = from[1] - target[1];
    return SquareRoot0(difference.dx * difference.dx + difference.dz * difference.dz);
}

/* 0x8004428C */
int DecelerateToSpeedXZ(Actor *entity, int minSpeed)
{
    int x;
    int z;
    x = entity->velocity.x;
    z = entity->velocity.z;
    if (SquareRoot0(x * x + z * z) > minSpeed) {
        entity->velocity.x -= entity->acceleration.x;
        entity->velocity.z -= entity->acceleration.z;
        if ((x ^ entity->velocity.x) < 0 || (entity->velocity.z ^ z) < 0) {
            return 1;
        }
        return 0;
    }
    return 1;
}

/* 0x80044410 */
int ApproachHorizontalSpeed(EntityBody *entity, int targetSpeed)
{
    int x, z, ox, oz;
    x = entity->velocity.x;
    z = entity->velocity.z;
    if (targetSpeed >= SquareRoot0(x * x + z * z)) {
        entity->velocity.x += entity->acceleration.x;
        entity->velocity.z += entity->acceleration.z;
        x = entity->velocity.x;
        z = entity->velocity.z;
        if (targetSpeed <= SquareRoot0(x * x + z * z)) {
            return 1;
        }
    } else {
        ox = entity->velocity.x;
        oz = entity->velocity.z;
        entity->velocity.x -= entity->acceleration.x;
        entity->velocity.z -= entity->acceleration.z;
        x = entity->velocity.x;
        z = entity->velocity.z;
        if (targetSpeed >= SquareRoot0(x * x + z * z) || (ox ^ x) < 0 || (oz ^ z) < 0) {
            return -1;
        }
    }
    return 0;
}

/* 0x80044204 */
int AccelerateToSpeedXZ(EntityBody *body, int limit)
{
    int x = body->velocity.x;
    int z = body->velocity.z;
    if (SquareRoot0(x * x + z * z) >= limit) {
        return 1;
    }
    body->velocity.x += body->acceleration.x;
    body->velocity.z += body->acceleration.z;
    return 0;
}

/* 0x800420A0 */
int TurnEntityTowardNoSnap(EntityBody *entity, uint32_t heading, int step)
{
    int delta;
    int stepSize;
    delta = ShortestAngleDelta12(entity->rotation.heading, heading);
    stepSize = step;
    if (step < 0) {
        stepSize = -step;
    }
    if (delta >= stepSize) {
        entity->rotation.heading += (short)step;
    }
    if (delta <= -stepSize) {
        entity->rotation.heading -= (short)step;
    }
    return delta;
}

/* 0x80042124 */
int TurnEntityToward(EntityBody *entity, uint32_t heading, int step)
{
    int delta;
    int stepSize;
    delta = ShortestAngleDelta12(entity->rotation.heading, heading);
    stepSize = step;
    if (step < 0) {
        stepSize = -step;
    }
    if ((uint32_t)(delta + stepSize) <= (uint32_t)(stepSize * 2)) {
        if (step > 0) {
            entity->rotation.heading += (short)delta;
        } else {
            entity->rotation.heading -= (short)delta;
        }
    } else {
        if (delta > stepSize) {
            entity->rotation.heading += (short)step;
        }
        if (delta < -stepSize) {
            entity->rotation.heading -= (short)step;
        }
    }
    return delta;
}

/* 0x80042294 */
int CalcArcSpeedY(EntityPosition *from, EntityPosition *to, int speed, int gravity, uint32_t maxDistance)
{
    uint32_t distance;
    int time;
    distance = GetDistanceXZ(from, to);
    if (distance > maxDistance) {
        distance = maxDistance;
    }
    time = distance << 16;
    if (speed != 0 && time != 0) {
        time /= speed << 12;
        if (time != 0) {
            return -((from->y.value - to->y.value) / time + ((gravity << 12) * time >> 1) >> 12);
        }
    }
    return -((speed << 12) >> 12);
}

/* 0x80042584 */
int ComputeFixedPointProjectionTerm(int speed, int deceleration)
{
    if (deceleration == 0) {
        return 0x7fffffff;
    }
    if (speed < deceleration) {
        speed = -speed;
        deceleration = -deceleration;
    }
    speed <<= 12;
    deceleration <<= 12;
    return (speed >> 1) * (-speed / deceleration);
}

typedef union OrientationMatrix {
    int words[8];
    EntityMatrix matrix;
} OrientationMatrix;

/* 0x800421DC */
void *BuildOrientationFromVector(void *output, int x, int y, int z)
{
    OrientationMatrix rotation;
    LongVector vector;
    LongVector out;
    rotation.words[0] = 4096;
    rotation.words[1] = 0;
    rotation.words[2] = 4096;
    rotation.words[3] = 0;
    rotation.words[4] = 4096;
    rotation.matrix.translation[0] = 0;
    rotation.matrix.translation[1] = 0;
    rotation.matrix.translation[2] = 0;
    RotMatrixX(g_playerRotX, &rotation.matrix);
    vector.x = x;
    vector.y = y;
    vector.z = z;
    ApplyMatrixLV(&rotation.matrix, &vector, &out);
    *(LongVector *)output = out;
    return output;
}

/* 0x800423A8 */
ArcVelocity CalcArcVelocityAtAngle(EntityPosition *from, EntityPosition *to, int angle, int gravity,
                                   uint32_t maxDistance)
{
    /* Callers only use y and z, so the rest of velocity is never set. */
    ArcVelocity velocity;
    int distance;
    int slope;
    int drop;
    int speed;
    unsigned index;
    if ((angle & 0x7ff) == 0) {
        velocity.z = 0;
        velocity.y = 0;
        return velocity;
    }
    {
        distance = GetDistanceXZ(from, to);
        if ((uint32_t)distance > maxDistance) {
            distance = maxDistance;
        }
        index = (0U - (uint32_t)angle) & ANGLE_MASK;
        slope = (*(rcossin_tbl + index * 2) * 16) / *(1 + index * 2 + rcossin_tbl);
        drop = (from->y.parts.units - to->y.parts.units - ((int32_t)((uint32_t)distance * (uint32_t)slope) >> 4)) * 2;
        if (drop != 0) {
            speed =
                (int32_t)((uint32_t)distance * (uint32_t)((int32_t)((uint32_t)distance * (uint32_t)gravity) / drop));
            speed = SquareRoot0((int32_t)((speed < 0 ? 0U - (uint32_t)speed : (uint32_t)speed) << 4));
            velocity.y = -((int32_t)((uint32_t)speed * (uint32_t)slope) >> 4);
            velocity.z = speed;
        } else {
            velocity.z = 0;
            velocity.y = 0;
        }
    }
    return velocity;
}

#define g_sinCosPairs ((int16_t(*)[2])rcossin_tbl)

/* 0x80042670 */
ResidualVector MakeHeadingVectorXZ(int angle, short scale)
{
    ResidualVector vector;
    angle += ANGLE_180;
    vector.y = 0;
    vector.z = (short)((g_sinCosPairs[angle & ANGLE_MASK][1] * scale) >> 12);
    vector.x = (short)((g_sinCosPairs[angle & ANGLE_MASK][0] * scale) >> 12);
    return vector;
}

/* 0x80044CBC */
int GetEntityPartPosition(uint32_t handle, uint32_t part, uint16_t *position)
{
    Model *entityModel;
    int index;
    switch (GetEntityPool(handle)) {
        case 0:
            position[0] = g_player.partPositions[part].x;
            position[1] = g_player.partPositions[part].y;
            position[2] = g_player.partPositions[part].z;
            break;
        case 0x20:
            index = handle - ACTOR_FIRST_INDEX;
            GetModelPartPosition(&g_actors[index], part);
            break;
        case 0x60:
            index = handle - MODEL_FIRST_INDEX;
            entityModel = &g_models[index];
            position[0] = entityModel->position.components.x.parts.units;
            position[1] = entityModel->position.components.y.parts.units;
            position[2] = entityModel->position.components.z.parts.units;
            break;
        default:
            return -1;
    }
    return 0;
}

/* 0x8004406C */
uint32_t AdjustEntityLife(Player *player, int amount)
{
    short life;
    if (amount < 0) {
        if (g_gameplayPhase != 2 || IsGameFlagSet(FLAG_DAMAGE_OFF) != 0) {
            return 0;
        }
        g_lastDamage = -amount;
        g_lastDamageCopy = g_lastDamage;
    }
    if (player->life > 0 && amount < 0) {
        life = player->life + (short)amount;
        player->life = life;
        if (life < 0) {
            player->life = 0;
            return 1;
        }
        return 0;
    }
    return AddEntityLife(player, amount);
}

/* 0x80041ED0 */
int GetHeadingTo(const EntityPosition *target, const EntityPosition *from)
{
    int heading;
    heading = ratan2(from->x.value - target->x.value, from->z.value - target->z.value);
    return heading & ANGLE_MASK;
}

/* 0x80041F04 */
int GetHeadingToShort(const short *target, const short *from)
{
    int heading;
    heading = ratan2(from[0] - target[0], from[2] - target[2]);
    return heading & ANGLE_MASK;
}

/* 0x80041F38 */
int GetAngleTo2D(short *target, short *from)
{
    int heading;
    heading = ratan2(from[0] - target[0], from[1] - target[1]);
    return heading & ANGLE_MASK;
}

/* 0x80041F6C */
uint32_t GetPitchTo(const EntityPosition *target, const EntityPosition *from)
{
    int dx;
    int dz;
    dx = from->x.parts.units - target->x.parts.units;
    dz = from->z.parts.units - target->z.parts.units;
    return (ANGLE_270 - ratan2(SquareRoot0(dx * dx + dz * dz), from->y.parts.units - target->y.parts.units)) &
           ANGLE_MASK;
}

/* 0x80041FF0 */
uint32_t GetPitchToShort(const short *target, const short *from)
{
    int dx;
    int dz;
    dx = from[0] - target[0];
    dz = from[2] - target[2];
    return (ANGLE_270 - ratan2(SquareRoot0(dx * dx + dz * dz), from[1] - target[1])) & ANGLE_MASK;
}

/* 0x80041824 */
void MovePositionAtHeading(EntityPosition *position, uint32_t heading, int localX, int localY, int localZ)
{
    LongVector shift;
    RotateVectorY(&shift, heading, localX, localY, localZ);
    position->x.value += shift.x;
    position->y.value += shift.y;
    position->z.value += shift.z;
}

/* 0x80041890 */
void MoveShortPositionAtHeading(short *position, uint32_t heading, int localX, int localY, int localZ)
{
    LongVector shift;
    RotateVectorY(&shift, heading, localX, localY, localZ);
    position[0] += (short)(shift.x >> 16);
    position[1] += (short)(shift.y >> 16);
    position[2] += (short)(shift.z >> 16);
}

/* 0x80043E74 */
uint32_t AddZenny(int amount)
{
    GameplayState *gameplay = &g_gameplayState;
    if (gameplay->zenny < -amount) {
        return 0xffffffff;
    }
    gameplay->zenny += amount;
    if (gameplay->zenny > 9999999) {
        gameplay->zenny = 9999999;
    }
    return 0;
}

/* 0x80043EBC */
int AdjustReputation(int delta)
{
    GameplayState *gameplay = &g_gameplayState;
    int reputation;
    reputation = gameplay->reputation + delta;
    if (delta > 0) {
        if (reputation > 32767) {
            reputation = 32767;
        }
    } else if (reputation < -32767) {
        reputation = -32767;
    }
    gameplay->reputation = (short)reputation;
    switch (gameplay->reputationLevel) {
        case 0:
            if (reputation < 12288) {
                gameplay->reputationLevel = 1;
            }
            break;
        case 2:
            if (reputation > -12288) {
                gameplay->reputationLevel = 1;
            }
            break;
    }
    if (reputation > 16384) {
        gameplay->reputationLevel = 0;
    }
    if (reputation < -16384) {
        gameplay->reputationLevel = 2;
    }
    return gameplay->reputationLevel;
}

/* 0x80043F6C */
int AdjustUpgradeCostMeter(int delta)
{
    GameplayState *gameplay = &g_gameplayState;
    int meter;
    meter = gameplay->upgradeCostMeter + delta;
    if (delta > 0) {
        if (meter > 32767) {
            meter = 32767;
        }
    } else if (meter < -32767) {
        meter = -32767;
    }
    gameplay->upgradeCostMeter = (short)meter;
    switch (gameplay->upgradeCostLevel) {
        case 0:
            if (meter < 12288) {
                gameplay->upgradeCostLevel = 1;
            }
            break;
        case 2:
            if (meter > -12288) {
                gameplay->upgradeCostLevel = 1;
            }
            break;
    }
    if (meter > 16384) {
        gameplay->upgradeCostLevel = 0;
    }
    if (meter < -16384) {
        gameplay->upgradeCostLevel = 2;
    }
    return gameplay->upgradeCostLevel;
}

/* 0x800460BC */
int GetHeadingToSpawner(Actor *entity, PaddedShortVector *spawnerSpot)
{
    Spawner *spawners = g_spawners.groups;
    uint32_t index = g_spawnerByKind.kind.encounter;
    *spawnerSpot = spawners[index].position;
    return ratan2(entity->position.components.x.parts.units - spawnerSpot->x,
                  entity->position.components.z.parts.units - spawnerSpot->z) &
           ANGLE_MASK;
}

/* 0x80044180 */
Unit *AllocateAuxRuntimeRecord(uint32_t spawnFlags, int spawnX, int spawnY, int spawnZ)
{
    Unit *puff;
    puff = CreateCommonUnit();
    if (puff != 0) {
        puff->flags = 3;
        puff->type = 0;
        puff->variant = 0;
        puff->position.x = (uint16_t)spawnX;
        puff->position.y = (uint16_t)spawnY;
        puff->position.z = (uint16_t)spawnZ;
        puff->spawn.values.spawnValue = 0x80;
        puff->spawnFlags |= spawnFlags;
    }
    return puff;
}

/* 0x800464B0 */
uint32_t SpawnTriggerGroup(int group)
{
    if ((signed char)g_triggerSpawner < 0) {
        return 0;
    }
    return StartSpawnerGroup(&g_spawners.groups[g_spawnerByKind.kind.trigger], group);
}

/* 0x800466E8 */
int GetTriggerGroup(void)
{
    Spawner *spawner;
    if ((signed char)g_triggerSpawner >= 0) {
        spawner = g_spawners.groups;
        spawner += g_spawnerByKind.kind.trigger;
        if ((spawner->flagData.bytes.flags & SPAWNER_GROUP_OUT) != 0)
            goto found;
    }
    return -1;
found:
    return spawner->population.group.group;
}

/* 0x80046788 */
int GetTriggerGroupAlive(void)
{
    Spawner *spawner;
    if ((signed char)g_triggerSpawner < 0)
        return -1;
    spawner = g_spawners.groups;
    spawner += g_spawnerByKind.kind.trigger;
    if ((spawner->flagData.bytes.flags & SPAWNER_GROUP_OUT) != 0)
        return spawner->population.group.liveCount;
    return 0;
}

/* 0x80046738 */
int GetCountingGroup(void)
{
    Spawner *spawner;
    if (g_countingSpawner >= 0) {
        spawner = g_spawners.groups;
        spawner += g_spawnerByKind.kind.counting;
        if ((spawner->flagData.bytes.flags & SPAWNER_GROUP_OUT) != 0)
            goto found;
    }
    return -1;
found:
    return spawner->population.group.group;
}

/* 0x800465C0 */
uint32_t RestartTriggerGroup(int group)
{
    if ((signed char)g_triggerSpawner < 0) {
        return 0;
    }
    return RestartSpawnerGroup(&g_spawners.groups[g_spawnerByKind.kind.trigger], group);
}

/* 0x80046128 */
uint8_t *TrackSpawnFromActiveSpawner(uint8_t *entity, int stageFlag)
{
    Spawner *spawner;
    uint8_t *result;
    if ((signed char)g_triggerSpawner < 0) {
        return 0;
    }
    result = 0;
    {
        Spawner *spawners = g_spawners.groups;
        spawner = spawners + g_spawnerByKind.kind.trigger;
    }
    if ((spawner->flagData.bytes.flags & SPAWNER_GROUP_OUT) != 0) {
        result = TrackSpawnedEntity(spawner->flagData.bytes.kind, (EntityHeader *)entity, stageFlag);
        if (result != 0) {
            spawner->population.group.liveCount++;
        }
    }
    return result;
}

/* 0x80041978 */
void MovePositionByRotation(EntityPosition *position, EntityRotation *angles, int localX, int localY, int localZ)
{
    LongVector shift;
    shift = RotateVectorYXZ(angles, localX, localY, localZ);
    position->x.value += shift.x;
    position->y.value += shift.y;
    position->z.value += shift.z;
}

/* 0x800419E4 */
void MoveShortPositionByRotation(short *position, EntityRotation *angles, int localX, int localY, int localZ)
{
    LongVector shift;
    shift = RotateVectorYXZ(angles, localX, localY, localZ);
    position[0] += (short)(shift.x >> 16);
    position[1] += (short)(shift.y >> 16);
    position[2] += (short)(shift.z >> 16);
}

/* 0x8004433C */
/* Moves |*value| toward limit by step, keeping its sign. Below the limit it grows and returns 1 on reaching it; above,
   it shrinks and returns -1 once back at the limit or past zero; otherwise 0. */
int ApproachMagnitude(short *value, int step, int limit)
{
    int temp;
    int updated;
    if (limit >= abs(*value)) {
        temp = step;
        if (*value != 0 && ((*value ^ temp) & 0x8000)) {
            temp = -temp;
        }
        *value += temp;
        if (limit <= abs(*value)) {
            return 1;
        }
    } else {
        temp = *value;
        if (temp != 0 && ((temp ^ step) & 0x8000)) {
            step = -step;
        }
        *value -= step;
        updated = *value;
        if (limit >= abs(updated) || (temp ^ updated) < 0) {
            return -1;
        }
    }
    return 0;
}

/* 0x800417A8 */
void MoveEntityLocal(EntityBody *entity, int localX, int localY, int localZ)
{
    LongVector move;
    RotateVectorY(&move, entity->rotation.heading, localX, localY, localZ);
    entity->position.components.x.value += move.x;
    entity->position.components.y.value += move.y;
    entity->position.components.z.value += move.z;
}

/* 0x800418FC */
void MoveEntityByRotation(EntityBody *entity, int localX, int localY, int localZ)
{
    LongVector move;
    move = RotateVectorYXZ(&entity->rotation, localX, localY, localZ);
    entity->position.components.x.value += move.x;
    entity->position.components.y.value += move.y;
    entity->position.components.z.value += move.z;
}

/* 0x800425F8 */
LongVector BuildScaledAngleVector(int angle, int scale)
{
    LongVector vector;
    angle += ANGLE_180;
    vector.y = 0;
    vector.z = (int32_t)((uint32_t)g_sinCosPairs[angle & ANGLE_MASK][1] * (uint32_t)scale);
    vector.x = (int32_t)((uint32_t)g_sinCosPairs[angle & ANGLE_MASK][0] * (uint32_t)scale);
    return vector;
}

typedef union RotationMatrix {
    EntityMatrix matrix;
    int words[8];
} RotationMatrix;

/* 0x80041A50 */
void *RotateVectorY(void *result, int angle, int localX, int localY, int localZ)
{
    LongVector localVector;
    LongVector out;
    RotationMatrix matrix;
    matrix.words[0] = 4096;
    matrix.words[1] = 0;
    matrix.words[2] = 4096;
    matrix.words[3] = 0;
    matrix.words[4] = 4096;
    matrix.matrix.translation[0] = 0;
    matrix.matrix.translation[1] = 0;
    matrix.matrix.translation[2] = 0;
    RotMatrixY(angle, &matrix.matrix);
    localVector.x = localX << 12;
    localVector.y = localY << 12;
    localVector.z = localZ << 12;
    ApplyMatrixLV(&matrix.matrix, &localVector, &out);
    ORIGINAL_STACK_PAIR_FOR(WRITER_PLAYER_MOVE, 0x1F800310, (uint32_t)out.z, (uint32_t)matrix.words[0]); /* original stack */
    *(LongVector *)result = out;
    return result;
}

/* 0x80041B1C */
LongVector RotateVectorYXZ(EntityRotation *angles, int localX, int localY, int localZ)
{
    LongVector localVector;
    LongVector out;
    RotationMatrix matrix;
    matrix.words[0] = 4096;
    matrix.words[1] = 0;
    matrix.words[2] = 4096;
    matrix.words[3] = 0;
    matrix.words[4] = 4096;
    matrix.matrix.translation[0] = 0;
    matrix.matrix.translation[1] = 0;
    matrix.matrix.translation[2] = 0;
    RotMatrixYXZ((SVECTOR *)angles, &matrix.matrix);
    localVector.x = localX << 12;
    localVector.y = localY << 12;
    localVector.z = localZ << 12;
    ApplyMatrixLV(&matrix.matrix, &localVector, &out);
    return out;
}
