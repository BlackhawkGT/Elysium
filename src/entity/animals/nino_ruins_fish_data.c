#include "game_globals.h"
#include "nino_ruins_fish_functions.h"
#include "scalar_types.h"
#include "state_tables.h"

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
