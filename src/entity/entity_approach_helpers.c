#include "entity_approach_helpers.h"
#include "entity.h"
#include "game_functions.h"

/* 0x800F379C */
int TurnModelTowardPoint(Model *model, const EntityPosition *target, int step)
{
    int angle = GetHeadingTo(target, &model->position.coordinates);
    return TurnEntityToward((struct EntityBody *)(model), angle, step);
}
