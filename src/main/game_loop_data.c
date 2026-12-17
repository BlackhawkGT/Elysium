#include "main_game_loop.h"

/* Every bank's first packet buffer starts here; the second follows it by the bank's size. */
#define PRIM_PACKET_BASE FILE_MEMORY(0x801AE800u)

/* 0x80067E68 */
/* The two packet buffers of each bank; the exception screen uses bank 0. */
uint8_t *g_primPacketAreas[4][2] = {
    { (uint8_t *)PRIM_PACKET_BASE, (uint8_t *)(PRIM_PACKET_BASE + 0x22000) },
    { (uint8_t *)PRIM_PACKET_BASE, (uint8_t *)(PRIM_PACKET_BASE + 0x14000) },
    { (uint8_t *)PRIM_PACKET_BASE, (uint8_t *)(PRIM_PACKET_BASE + 0x8000) },
    { (uint8_t *)PRIM_PACKET_BASE, (uint8_t *)(PRIM_PACKET_BASE + 0x28000) },
};
