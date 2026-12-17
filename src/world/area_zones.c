#include "area_signal.h"
#include "game_functions.h"

/* 0x80046E00 */
int FindAreaSignalForEntity(void *argument, int signalIndex)
{
    EntityHeader *entity = argument;

    return FindAreaSignal(GetEntityPool(entity->index), entity->type, signalIndex);
}
