#include "character_functions.h"
#include "state_tables.h"

void Johnny_DefensePlatform_Init(Actor *self);
void Johnny_DefensePlatform_RunStep(Actor *self);
void Johnny_DefensePlatform_CarriedOrThrown(Actor *self);

/* 0x80104C9C in DAT/ST15T.BIN */
ActorFunc g_johnnyDefensePlatformStates[] = {
    Johnny_DefensePlatform_Init,
    Johnny_DefensePlatform_RunStep,
    Johnny_DefensePlatform_CarriedOrThrown,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_johnny_defense_platform_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_johnnyDefensePlatformStates, sizeof(g_johnnyDefensePlatformStates)},
    {"DAT/ST16T.BIN", (void *)&g_johnnyDefensePlatformStates, sizeof(g_johnnyDefensePlatformStates)},
    {0},
};
