#include "extending_beam_styles.h"
#include "game_functions.h"
#include "game_globals.h"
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
