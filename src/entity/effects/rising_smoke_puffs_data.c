#include "game_functions.h"
#include "game_globals.h"
#include "model_effect_state_dispatch.h"

void RisingSmokePuffs_Init(Model *self);
void RisingSmokePuffs_RiseAndDraw(Model *self);
void RemoveModelState(Model *self);

/* 0x80100E5C in DAT/ST27T.BIN; DAT/ST33T.BIN has a copy at 0x800F6914. */
ModelFunc g_risingSmokePuffsStates[3] = {
    RisingSmokePuffs_Init,
    RisingSmokePuffs_RiseAndDraw,
    RemoveModelState,
};

/* The same start timers, heights and frames left as g_risingPuffStartTimers and the two tables after it, then eight
   halfwords. */
/* JP 0x800F6920; US 0x800F6928 in DAT/ST3302T.BIN */
uint32_t g_unusedRisingSmokePuffData[7] = { 0x07120B00, 0x265A3A00, 0x392E3540, 0xFF88FFC4,
                                            0xFFECFFA6, 0xFFBAFF6A, 0xFFF6FFB0 };
