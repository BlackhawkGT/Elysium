#include "snowstorm_overlay.h"
#include "state_tables.h"

/* 0x800F1518 in DAT/ST02T.BIN */
SnowstormOverlayWave g_snowstormOverlayWaves[2] = {
    { 48, 16, 320, -240 },
    { 16, 0, -8, 8 },
};
