#include "state_tables.h"

void SaulKadaRuinsDoorKey_BounceThenSpin(Model *self);

/* 0x800F69A0 in DAT/ST3302T.BIN */
ModelFunc g_saulKadaRuinsDoorKeySteps[] = {
    SaulKadaRuinsDoorKey_BounceThenSpin,
};
