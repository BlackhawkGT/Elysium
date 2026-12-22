#include "shoebafun_sparkle.h"

void StarburstFlash_NinoRoof_Init(Unit *self, uint8_t *data);
void StarburstFlash_NinoRoof_DrawUntilExpired(Unit *self, uint8_t *rays);

/* 0x80107BBC in DAT/ST1802T.BIN */
void (*g_starburstFlashNinoRoofStates[])(Unit *self, uint8_t *data) = {
    StarburstFlash_NinoRoof_Init,
    StarburstFlash_NinoRoof_DrawUntilExpired,
};
