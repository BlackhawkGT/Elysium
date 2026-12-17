#include "mutti_turning.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "scalar_types.h"

/* 0x800F72B4 */
int MoveMuttiTowardTarget(Model *model, const EntityPosition *target, int step, int distance)
{
    int angle, current;
    void *position;
    model->velocity.z -= 2;
    if (model->velocity.z < -128)
        model->velocity.z = -128;
    position = &model->position;
    angle = GetHeadingTo(target, position);
    TurnEntityToward((struct EntityBody *)model, angle, step >> 4);
    MovePositionAtHeading(position, model->rotation.heading, 0, 0, model->velocity.z);
    current = GetDistanceXZ(position, target);
    if (current <= distance)
        return -1;
    return (unsigned)(current + 128) < 256;
}
