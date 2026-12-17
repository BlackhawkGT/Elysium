#include "explosion_flash.h"
#include "state_tables.h"

void ExplosionFlash_Init(Unit *self, uint8_t *data);

/* 0x800F61B0 in DAT/ST03T.BIN */
void (*g_explosionFlashStates[])(Unit *self, uint8_t *data) = {
    ExplosionFlash_Init,
    ExplosionFlash_DrawRays,
    ExplosionFlash_DrawFadingSprites,
};
