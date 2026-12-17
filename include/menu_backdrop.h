#ifndef MML2_MENU_BACKDROP_H
#define MML2_MENU_BACKDROP_H

#include "gpu_primitives.h"
#include "packet_tags.h"
#include "gameplay_state.h"

typedef struct MenuBackdropTile {
    uint32_t tag;
    uint32_t color;
    uint32_t xy;
    uint32_t wh;
} MenuBackdropTile;

/* The draw-mode commands use the same 20-byte stride as the sprites. */
typedef union MenuBackdropPacket {
    DR_MODE drawMode;
    SPRT sprite;
    MenuBackdropTile tile;
} MenuBackdropPacket;

#endif
