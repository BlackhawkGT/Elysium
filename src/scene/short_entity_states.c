#include "entity.h"
#include "game_functions.h"
#include "game_macros.h"
#include "libgte.h"
#include "short_entity_states.h"
#include "units.h"
#include <INLINE_C.H>

/* 0x800FA190 */
void RemoveUnitAndLinkedModel(Unit *unit, StreamUnitData *data)
{
    void *model = data->streamModel;
    if (model)
        RemoveModel(model);
    RemoveUnit(unit);
}
