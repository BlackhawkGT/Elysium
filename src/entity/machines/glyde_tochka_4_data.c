#include "state_tables.h"

void GlydeTochka_Init(Actor *self);
void GlydeTochka_RunStep(Actor *self);
void GlydeTochka_ExplodeAndDropPickups(Actor *self);

/* 0x801034C4 in DAT/ST1F01T.BIN */
ActorFunc g_glydeTochkaStates[] = {
    GlydeTochka_Init,
    GlydeTochka_RunStep,
    GlydeTochka_ExplodeAndDropPickups,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glyde_tochka_4_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_glydeTochkaStates, sizeof(g_glydeTochkaStates)},
    {"DAT/ST1F02T.BIN", (void *)&g_glydeTochkaStates, sizeof(g_glydeTochkaStates)},
    {"DAT/ST1FT.BIN", (void *)&g_glydeTochkaStates, sizeof(g_glydeTochkaStates)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeTochkaStates, sizeof(g_glydeTochkaStates)},
    {"DAT/ST30T.BIN", (void *)&g_glydeTochkaStates, sizeof(g_glydeTochkaStates)},
    {0},
};
