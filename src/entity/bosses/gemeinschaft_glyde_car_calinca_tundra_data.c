#include "entity_helpers.h"
#include "glyde_car_steps.h"
#include "state_tables.h"

void GemeinschaftGlydeCar_CalincaTundra_Init(Actor *self);
void GemeinschaftGlydeCar_CalincaTundra_RunStep(Actor *self);

/* 0x800FD6C8 in DAT/ST0E01T.BIN */
ActorFunc g_glydeCarStates[] = {
    GemeinschaftGlydeCar_CalincaTundra_Init,
    GemeinschaftGlydeCar_CalincaTundra_RunStep,
    RemoveActorState,
};
