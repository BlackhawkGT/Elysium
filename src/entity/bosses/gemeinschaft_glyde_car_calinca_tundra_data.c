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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_gemeinschaft_glyde_car_calinca_tundra_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_glydeCarStates, sizeof(g_glydeCarStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_glydeCarStates, sizeof(g_glydeCarStates)},
    {"DAT/ST0ET.BIN", (void *)&g_glydeCarStates, sizeof(g_glydeCarStates)},
    {0},
};
