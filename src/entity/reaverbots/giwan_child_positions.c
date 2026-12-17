#include "entity.h"
#include "player.h"
#include "game_functions.h"
#include "game_globals.h"
#include "giwan_children.h"
#include "giwan_kuruguru.h"
#include "struct_copies.h"

/* 0x800ECDD0 */
void Giwan_UpdateChildUnitPositions(Actor *self)
{
    GiwanData *data;
    uint8_t *unitId;
    int16_t *position;
    Unit *unit;
    unsigned unitsLeft;
    unsigned previousCount;
    LongVector rotated;
    data = GIWAN_DATA(self);
    position = g_giwanUnitPositions;
    unitId = GIWAN_CHILD_UNITS_DATA(self)->unitIds;
    unitsLeft = 3;
    do {
        if (*unitId != 0) {
            unit = g_units + (*unitId - UNIT_FIRST_INDEX);
            if ((unit->flags & ENTITY_ACTIVE) != 0) {
                RotateVectorY(&rotated, data->trackAngle * 16, position[0] * 16, position[1] * 16, position[2] * 16);
                unit->position.x = rotated.x >> 16;
                unit->position.y = rotated.y >> 16;
                unit->position.z = rotated.z >> 16;
            }
        }
        position += 4;
        unitId++;
        previousCount = unitsLeft;
        unitsLeft--;
    } while (previousCount != 0);
}
