#include "ps1_libgte.h"
#include "angles.h"
#include "common_unit_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "geetz_wingtip_trail_work.h"
#include "player_record.h"
#include "player_struct.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "world_units.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "game_macros.h"
#include "giwan_children.h"
#include "giwan_controller_steps.h"
#include "giwan_kuruguru.h"
#include "giwan_sight.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "scene_event_helpers.h"
#include "world_map_positions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_glyde_gun.h"
#include "entity_sight_checks.h"
#include "player_views.h"
#include "hit_record.h"
#include "libgte.h"
#include "struct_copies.h"
#include "model_part_transform_views.h"
#include <INLINE_C.H>
#include "entity_allocators.h"

signed char g_giwanOpenDirectionSteps[7][4] = {
    /* 0 */ { 1, 1, 1, 1 },
    /* 1 */ { 0, 0, 0, 0 },
    /* 2 */ { 0, 1, 0, 1 },
    /* 3 */ { -1, -1, -1, -1 },
    /* 4 */ { -1, 1, -1, 1 },
    /* 5 */ { 0, -1, 0, -1 },
    /* 6 */ { 1, 0, -1, 0 },
};

/* 0x800EAAEC */
int Giwan_PickOpenDirection(Actor *self, int angleStep, int playerTolerance)
{
    signed char(*choices)[4];
    int openMask;
    int previousIndex;
    uint32_t random;
    uint32_t angle;
    uint32_t testAngle;
    uint32_t preferred;
    uint32_t choice;
    int i;
    int angleToPlayer;
    short pos[3];
    openMask = 7;
    angle = (uint16_t)self->rotation.heading & ANGLE_MASK;
    pos[0] = self->position.components.x.parts.units;
    pos[1] = self->position.components.y.parts.units - 100;
    pos[2] = self->position.components.z.parts.units;
    testAngle = angle - angleStep;
    i = 2;
    do {
        if (TestMapLineAhead(self, pos, testAngle, 375) < 0) {
            openMask ^= 1 << i;
        }
        testAngle += angleStep;
        previousIndex = i;
        i--;
    } while (previousIndex != 0);
    preferred = 0;
    if (playerTolerance != 0) {
        angleToPlayer = ShortestAngleDelta12(self->rotation.heading,
                                             GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
        preferred = 2;
        if (angleToPlayer < -playerTolerance) {
            preferred = 4;
        }
        if (angleToPlayer > playerTolerance) {
            preferred = 1;
        }
    }
    if (openMask != 0) {
        choice = preferred & openMask;
        if (choice != 0) {
            return angle + angleStep * (1 - (choice >> 1));
        }
        choices = g_giwanOpenDirectionSteps;
        openMask--;
        random = g_randomSeed = ((g_randomSeed << 1) + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        return angle + angleStep * ((signed char *)choices)[(openMask << 2) + (random & 3)];
    }
    return angle + ANGLE_180;
}

/* 0x800ECED0 */
void Giwan_SetChildUnitsMode(Actor *self, uint8_t mode)
{
    uint8_t *unitId;
    Unit *unit;
    int unitsLeft;
    int previousCount;
    unitId = GIWAN_CHILD_UNITS_DATA(self)->unitIds;
    unitsLeft = 3;
    do {
        if (*unitId != 0) {
            unit = g_units + (*unitId - UNIT_FIRST_INDEX);
            if ((unit->flags & ENTITY_ACTIVE) != 0)
                unit->subPhase = mode;
        }
        unitId++;
        previousCount = unitsLeft;
        unitsLeft--;
    } while (previousCount != 0);
}

/* 0x800ECCD4 */
void Giwan_SpawnChildUnits(Actor *self)
{
    int count;
    Unit *unit;
    int16_t *positions;
    uint8_t *unitIds;
    int previousIndex;
    GiwanChildUnitsData *data;
    data = GIWAN_CHILD_UNITS_DATA(self);
    positions = g_giwanUnitPositions;
    unitIds = data->unitIds;
    count = 3;
    do {
        unit = CreateStageUnit();
        if (unit != 0) {
            unit->flags = 1;
            unit->type = 6;
            unit->variant = 1;
            unit->spawnFlags |= 6;
            unit->phase = 6;
            unit->subPhase = 0;
            unit->spawn.owner = (EntityBody *)self;
            unit->position.x = positions[0];
            unit->position.y = positions[1];
            unit->position.z = positions[2];
            unit->extra.part = 1;
            *unitIds = unit->index;
            unitIds++;
            positions += 4;
        } else {
            data->unitIds[count] = 0;
        }
        previousIndex = count;
        count--;
    } while (previousIndex != 0);
}

/* 0x800EBBE4 */
int Giwan_CheckSeesPlayer(Actor *self, int halfAngle)
{
    int result;
    int flags;
    int distance;
    int sightState;
    Player *player = &PLAYER_DATA(&g_player)->player;
    flags = 0;
    result = 1;
    if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading,
                                        GetHeadingTo(&player->position.coordinates, &self->position.coordinates)) +
                   halfAngle) <= (uint32_t)(halfAngle * 2)) {
        result = 2;
        distance = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
        if (distance < 5000) {
            result = 0;
            if (distance < 600) {
                flags = GIWAN_PLAYER_NEAR;
            }
            sightState = (signed char)self->spawn.settings.spawnSetting;
            if ((sightState & SIGHT_CHECK_STARTED) == 0) {
                StartSightCheckToPlayer(self, 2, GetModelPartPosition(self, 1), 0x1000020,
                                        &self->spawn.settings.spawnSetting, 8);
                flags |= GIWAN_SIGHT_PENDING;
            } else if ((sightState & SIGHT_CHECK_DONE) != 0) {
                if ((sightState & SIGHT_CHECK_BLOCKED) != 0) {
                    result = 3;
                }
                self->spawn.settings.spawnSetting = 0;
            } else {
                flags |= GIWAN_SIGHT_PENDING;
            }
        }
    }
    return result | flags;
}

/* 0x800EC318 */
void Giwan_SetHitShapes(Actor *self)
{
    uint32_t armHitKind;
    uint32_t armDamage;
    ModelPartMatrixCopy matrix;
    LongVector rotated;
    PaddedShortVector point;
    EntityStats *stats;
    GiwanData *data;
    uint32_t bodyDamage;
    uint32_t bodyHitKind;
    PartPosition *cur;
    PartPosition *partPosition;
    int i;
    bodyHitKind = HIT_BODY;
    stats = &g_entityStats[self->type][self->statsRow];
    data = GIWAN_DATA(self);
    data->hit.flags = 0;
    g_giwanFrontHit = 0;
    bodyDamage = stats->contactDamage;
    if (data->status & GIWAN_STRIKING) {
        armHitKind = HIT_ATTACK | HIT_KNOCKDOWN;
        armDamage = stats->attackDamage;
    } else {
        armHitKind = HIT_BODY;
        armDamage = bodyDamage;
    }
    if (self->life < 0) {
        bodyHitKind = armHitKind = HIT_TOUCH;
    }
    partPosition = GetModelPartPosition(self, 0);
    AddHitSphere(&partPosition->x, &data->hit, self->index << 24 | 0x40002d, bodyHitKind | bodyDamage);
    partPosition = GetModelPartPosition(self, 0xc);
    AddHitSphere(&partPosition->x, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x400014),
                 bodyHitKind | HIT_NO_DANGER_WARNING | bodyDamage);
    partPosition = GetModelPartPosition(self, 0xf);
    AddHitSphere(&partPosition->x, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x400014),
                 bodyHitKind | HIT_NO_DANGER_WARNING | bodyDamage);
    cur = GetModelPartPosition(self, 2);
    for (i = 3; i < 5; i++) {
        partPosition = cur;
        cur = GetModelPartPosition(self, i);
        AddHitCapsule(&partPosition->x, 18, &cur->x, 18, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x401000),
                      bodyHitKind | HIT_NO_DANGER_WARNING | bodyDamage);
    }
    partPosition = cur;
    cur = GetModelPartPosition(self, i);
    AddHitCapsule(&partPosition->x, 18, &cur->x, 18, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x401000),
                  HIT_NO_DANGER_WARNING | armHitKind | armDamage);
    cur = GetModelPartPosition(self, 6);
    for (i = 7; i < 9; i++) {
        partPosition = cur;
        cur = GetModelPartPosition(self, i);
        AddHitCapsule(&partPosition->x, 18, &cur->x, 18, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x401000),
                      bodyHitKind | HIT_NO_DANGER_WARNING | bodyDamage);
    }
    partPosition = cur;
    cur = GetModelPartPosition(self, i);
    AddHitCapsule(&partPosition->x, 18, &cur->x, 18, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x401000),
                  HIT_NO_DANGER_WARNING | armHitKind | armDamage);
    data->status &= ~GIWAN_STRIKING;
    partPosition = GetModelPartPosition(self, 0);
    data->hit.x = partPosition->x;
    data->hit.z = partPosition->z;
    partPosition = GetModelPartPosition(self, 0);
    matrix.copy.v[0] = 4096;
    matrix.copy.v[1] = 0;
    matrix.copy.v[2] = 4096;
    matrix.copy.v[3] = 0;
    matrix.copy.v[4] = 4096;
    matrix.copy.v[5] = 0;
    matrix.copy.v[6] = 0;
    matrix.copy.v[7] = 0;
    RotMatrixY(self->rotation.heading, &matrix.matrix);
    gte_SetRotMatrix(&matrix.matrix);
    gte_SetTransMatrix(&matrix.matrix);
    point.x = 0;
    point.y = 128;
    point.z = 100;
    gte_ldv0(&point);
    gte_rt();
    gte_stlvnl(&rotated);
    point.x = partPosition->x + (short)rotated.x;
    point.y = partPosition->y + (short)rotated.y;
    point.z = partPosition->z + (short)rotated.z;
    AddHitSphere(&point.x, &g_giwanFrontHitRecord.record,
                 self->index << 24 | (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | 0x400014),
                 bodyHitKind | HIT_NO_DANGER_WARNING | bodyDamage);
    g_giwanFrontHitX = point.x;
    g_giwanFrontHitZ = point.z;
}
