#include "ps1_libgte.h"
#include "entity_allocators.h"
#include "player_struct.h"

#include "ps1_libc.h"
#include "spawn_group_queries.h"
#include "spawner_operations.h"
#include "main_resource_slots.h"
#include "world_functions.h"
#include "game_globals.h"
#include "struct_copies.h"
#include "position_math_functions.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "gameplay_state.h"
#include "scalar_types.h"
#include "angles.h"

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
