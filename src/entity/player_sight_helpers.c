#include "angles.h"
#include "entity.h"
#include "entity_link_helpers.h"
#include "entity_sight_checks.h"
#include "entity_sight_line.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "player_struct.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "ps1_libgte.h"
#include "spawners.h"
#include "struct_copies.h"

/* 0x800457AC */
uint32_t StoreEntityLink(uint16_t *link, uint32_t sphereId)
{
    uint32_t encoded;
    sphereId >>= 24;
    *link = *link & 0x80ff;
    encoded = EncodeEntityIdForLink(sphereId);
    *link = *link | (uint16_t)encoded;
    return sphereId;
}

/* 0x80044F10 */
SmallEntity *StartSightCheckToPlayer(Actor *entity, uint32_t height, const PartPosition *from, uint32_t range,
                                     uint8_t *result, uint32_t maxSteps)
{
    return StartSightCheck(entity, height, from, range, 0, result, maxSteps);
}

extern Player g_player;

/* 0x80044DEC */
int TestLineOfSightToPlayer(uint32_t flags, const int16_t *from, uint32_t settings)
{
    return TestLineOfSight(flags, from, (const void *)&g_player.partPositions[0], settings);
}

/* 0x800456E8 */
int GetFlankHeading(Actor *entity, EntityBody *target, uint16_t *side, int closeRange)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int dx;
    int dz;
    int heading;

    closeRange *= closeRange;
    heading = GetHeadingTo(&target->position.coordinates, &entity->position.coordinates);
    dx = entity->position.components.x.parts.units - target->position.components.x.parts.units;
    dz = entity->position.components.z.parts.units - target->position.components.z.parts.units;
    if (dx * dx + dz * dz < closeRange) {
        heading = -heading;
    } else if (*side & 1) {
        heading += ANGLE_90;
    } else {
        heading -= ANGLE_90;
    }
    return heading;
}

/* 0x800451CC */
int CheckOutsideViewOrRange(EntityBody *entity, EntityBody *target, int halfAngle, int range)
{
    int result;
    result = 0;
    if ((uint32_t)(ShortestAngleDelta12(entity->rotation.heading,
                                        GetHeadingTo(&target->position.coordinates, &entity->position.coordinates)) +
                   halfAngle) > (uint32_t)(halfAngle * 2)) {
        result = 1;
    }
    if (GetDistanceXZ(&entity->position.coordinates, &target->position.coordinates) > range) {
        result |= 2;
    }
    return result;
}

/* 0x80045520 */
int GetCircleHeadingAroundPlayer(Actor *entity, uint16_t *flags, int inner, int outer)
{
    EntityPosition target;
    int angle, dx, dz, dist;
    target = g_player.position.coordinates;
    angle = GetHeadingTo(&target, &entity->position.coordinates);
    dx = entity->position.components.x.parts.units - target.x.parts.units;
    dz = entity->position.components.z.parts.units - target.z.parts.units;
    dist = SquareRoot0((int32_t)((uint32_t)dx * dx + (uint32_t)dz * dz));
    if (dist < inner) {
        angle = -angle;
    } else if (dist < outer) {
        angle += (*flags & 1) ? 1024 : -1024;
    }
    return angle;
}

/* 0x8004560C */
int GetCircleHeadingAroundEntity(Actor *entity, EntityBody *target, uint16_t *flags, int inner, int outer)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int angle;
    int dx;
    int dz;
    int distance;
    angle = GetHeadingTo(&target->position.coordinates, &entity->position.coordinates);
    dx = entity->position.components.x.parts.units - target->position.components.x.parts.units;
    dz = entity->position.components.z.parts.units - target->position.components.z.parts.units;
    distance = SquareRoot0((int32_t)((uint32_t)dx * dx + (uint32_t)dz * dz));
    if (distance < inner) {
        angle = -angle;
    } else if (distance < outer) {
        if ((*flags & 1) != 0) {
            angle += 1024;
        } else {
            angle -= 1024;
        }
    }
    return angle;
}

/* 0x800EF170 */
int IsPlayerStandingOnEntity(const void *entity)
{
    Player *player = &g_player;
    /* Compares the addresses without their memory segment bits. */
    if (player->onEntity && (((uintptr_t)player->groundEntity & 0x1fffff) == ((uintptr_t)entity & 0x1fffff)))
        return 1;
    return 0;
}

/* 0x80045168 */
uint32_t UpdateOffscreenFlag(Actor *entity, uint32_t distance)
{
    if (entity->engineFlags & ENGINE_ALWAYS_IN_VIEW)
        return 0;
    if (IsOffScreenAndFar(&entity->position.coordinates, distance) != 0) {
        entity->engineFlags |= ENGINE_OUT_OF_VIEW;
        return 0xffffffff;
    }
    entity->engineFlags &= ~ENGINE_OUT_OF_VIEW;
    return 0;
}
