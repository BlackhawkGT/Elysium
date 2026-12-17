#include "extending_beam_styles.h"
#include "game_globals.h"
#include "game_functions.h"
#include "model_effect_state_dispatch.h"

void ExtendingBeam_Init(Model *self);
void ExtendingBeam_ExtendStrip(Model *self);
void ExtendingBeam_ShrinkStrip(Model *self);

/* 0x800FDA20 in DAT/ST0E01T.BIN */
ModelFunc g_extendingBeamStates[3] = {
    ExtendingBeam_Init,
    ExtendingBeam_ExtendStrip,
    ExtendingBeam_ShrinkStrip,
};

/* Nothing reads these words. */
/* 0x800FDA2C in DAT/ST0E01T.BIN */
uint32_t g_unusedExtendingBeamWords[3] = { 0, 0, 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_extending_beam_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_extendingBeamStates, sizeof(g_extendingBeamStates)},
    {"DAT/ST0E01T.BIN", (void *)&g_unusedExtendingBeamWords, sizeof(g_unusedExtendingBeamWords)},
    {"DAT/ST0E02T.BIN", (void *)&g_extendingBeamStates, sizeof(g_extendingBeamStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_unusedExtendingBeamWords, sizeof(g_unusedExtendingBeamWords)},
    {"DAT/ST0ET.BIN", (void *)&g_extendingBeamStates, sizeof(g_extendingBeamStates)},
    {"DAT/ST0ET.BIN", (void *)&g_unusedExtendingBeamWords, sizeof(g_unusedExtendingBeamWords)},
    {"DAT/ST3501T.BIN", (void *)&g_extendingBeamStates, sizeof(g_extendingBeamStates)},
    {"DAT/ST35T.BIN", (void *)&g_extendingBeamStates, sizeof(g_extendingBeamStates)},
    {"DAT/ST41T.BIN", (void *)&g_extendingBeamStates, sizeof(g_extendingBeamStates)},
    {"DAT/ST41T.BIN", (void *)&g_unusedExtendingBeamWords, sizeof(g_unusedExtendingBeamWords)},
    {"DAT/ST42T.BIN", (void *)&g_extendingBeamStates, sizeof(g_extendingBeamStates)},
    {"DAT/ST42T.BIN", (void *)&g_unusedExtendingBeamWords, sizeof(g_unusedExtendingBeamWords)},
    {0},
};
