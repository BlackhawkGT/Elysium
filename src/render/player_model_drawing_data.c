#include "player_drawing.h"

/* clang-format off */
/* 0x8006ACD0 - seven meshes per body variant, at fixed places in the player's model data (loaded at 0x80110800) */
uint8_t *g_playerMeshes[21] = {
    (uint8_t *)FILE_MEMORY(0x80110880), (uint8_t *)FILE_MEMORY(0x80111360), (uint8_t *)FILE_MEMORY(0x80112EF0), (uint8_t *)FILE_MEMORY(0x80113340),
    (uint8_t *)FILE_MEMORY(0x801125D0), (uint8_t *)FILE_MEMORY(0x80112A20), (uint8_t *)FILE_MEMORY(0x80112000),
    (uint8_t *)FILE_MEMORY(0x80110880), (uint8_t *)FILE_MEMORY(0x80111680), (uint8_t *)FILE_MEMORY(0x80113400), (uint8_t *)FILE_MEMORY(0x80113400),
    (uint8_t *)FILE_MEMORY(0x80112700), (uint8_t *)FILE_MEMORY(0x80112D00), (uint8_t *)FILE_MEMORY(0x80112280),
    (uint8_t *)FILE_MEMORY(0x80110880), (uint8_t *)FILE_MEMORY(0x80111680), (uint8_t *)FILE_MEMORY(0x80113500), (uint8_t *)FILE_MEMORY(0x80113500),
    (uint8_t *)FILE_MEMORY(0x80112700), (uint8_t *)FILE_MEMORY(0x80112C00), (uint8_t *)FILE_MEMORY(0x80112280)
};
/* clang-format on */
