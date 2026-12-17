#include "ps1_libgte.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player_struct.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "spawners.h"
#include "struct_copies.h"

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
