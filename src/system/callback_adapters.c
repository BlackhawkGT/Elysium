#include "callback_adapters.h"
#include "game_functions.h"

/* 0x800E7AB8 */
void RemoveActorFromDataState(Actor *self, void *context)
{
    (void)context;
    RemoveActor(self);
}
