#include "entity_removal.h"
#include "game_functions.h"

/* 0x8003E404 */
unsigned GetEntityPool(unsigned value)
{
    if (value < 0x20)
        value &= 0x10;
    else {
        value &= 0xE0;
        if (value == 0x80)
            value = 0x60;
        if (value == 0xC0)
            value = 0xA0;
    }
    return value;
}

/* 0x800C0860 */
void RemoveEntity(EntityHeader *object)
{
    switch (GetEntityPool(object != 0 ? object->index : 0)) {
        case 0x20:
            RemoveActor(object);
            break;
        case 0x60:
            RemoveModel(object);
            break;
        case 0xA0:
            RemoveUnit(object);
            break;
        case 0xE0:
            RemoveSmallEntity(object);
            break;
        case 0x40:
            RemoveObject(object);
            break;
    }
}
