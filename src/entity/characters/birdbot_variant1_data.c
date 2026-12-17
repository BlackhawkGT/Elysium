#include "character_functions.h"
#include "entity_helpers.h"
#include "state_tables.h"

void Birdbot_InitBesideParent(Actor *self);
void Birdbot_Variant1_RunStep(Actor *self);
void Birdbot_RunVariant1State(Actor *self);

/* 0x801049CC in DAT/ST15T.BIN */
ActorFunc g_birdbotVariant1States[] = {
    Birdbot_InitBesideParent, Birdbot_Variant1_RunStep, Birdbot_RunVariant1State,
    Birdbot_DieAndSpawnPilot, RemoveActorState,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_birdbot_variant1_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_birdbotVariant1States, sizeof(g_birdbotVariant1States)},
    {"DAT/ST16T.BIN", (void *)&g_birdbotVariant1States, sizeof(g_birdbotVariant1States)},
    {"DAT/ST1703T.BIN", (void *)&g_birdbotVariant1States, sizeof(g_birdbotVariant1States)},
    {"DAT/ST1704T.BIN", (void *)&g_birdbotVariant1States, sizeof(g_birdbotVariant1States)},
    {"DAT/ST1706T.BIN", (void *)&g_birdbotVariant1States, sizeof(g_birdbotVariant1States)},
    {"DAT/ST17T.BIN", (void *)&g_birdbotVariant1States, sizeof(g_birdbotVariant1States)},
    {"DAT/ST3001T.BIN", (void *)&g_birdbotVariant1States, sizeof(g_birdbotVariant1States)},
    {"DAT/ST30T.BIN", (void *)&g_birdbotVariant1States, sizeof(g_birdbotVariant1States)},
    {"DAT/ST31T.BIN", (void *)&g_birdbotVariant1States, sizeof(g_birdbotVariant1States)},
    {0},
};
