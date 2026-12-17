#include "nino_ruins_fish_functions.h"
#include "state_tables.h"
#include "game_globals.h"
#include "scalar_types.h"

void NinoRuinsFish_Init(Actor *self);
void NinoRuinsFish_RunStep(Actor *self);
void NinoRuinsFish_DropPickupsAndRemove(Actor *self);

/* 0x800FB714 in DAT/ST36T.BIN */
ActorFunc g_ninoRuinsFishStates[] = {
    NinoRuinsFish_Init,
    NinoRuinsFish_RunStep,
    NinoRuinsFish_DropPickupsAndRemove,
};

void NinoRuinsFish_SwimAround(Actor *self);
void NinoRuinsFish_Stunned(Actor *self);

/* 0x800FB720 in DAT/ST36T.BIN */
ActorFunc g_ninoRuinsFishSteps[] = {
    NinoRuinsFish_SwimAround,
    NinoRuinsFish_Stunned,
};

/* JP 0x800FB728; US 0x800FB710 in DAT/ST36T.BIN */
int16_t g_unusedNinoRuinsFishThrowData[16] = {
    40, -90, 0, 0, -60, -64, 60, 0, 90, -100, 0, 0, -100, -20, 60, 0,
};

/* 0x800FB748 in DAT/ST36T.BIN */
uint8_t g_ninoRuinsFishScales[28] = {
    0, 128, 128, 0, 64, 128, 128, 0, 128, 192, 0, 0, 0, 0, 0, 0, 64, 192, 64, 0, 128, 192, 128, 0, 128, 0, 128, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_animals_nino_ruins_fish_data[] = {
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsFishScales, sizeof(g_ninoRuinsFishScales)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsFishStates, sizeof(g_ninoRuinsFishStates)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsFishSteps, sizeof(g_ninoRuinsFishSteps)},
    {"DAT/ST36T.BIN", (void *)&g_unusedNinoRuinsFishThrowData, sizeof(g_unusedNinoRuinsFishThrowData)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsFishScales, sizeof(g_ninoRuinsFishScales)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsFishStates, sizeof(g_ninoRuinsFishStates)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsFishSteps, sizeof(g_ninoRuinsFishSteps)},
    {"DAT/ST38T.BIN", (void *)&g_unusedNinoRuinsFishThrowData, sizeof(g_unusedNinoRuinsFishThrowData)},
    {0},
};
