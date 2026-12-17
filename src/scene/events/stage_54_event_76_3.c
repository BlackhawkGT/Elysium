#include "clear_time_screen.h"
#include "draw_env.h"
#include "flag_names.h"
#include "game_globals.h"
#include "libgpu.h"
#include "packet_tags.h"
#include "scene_functions.h"

/* 0x800F0F3C */
void DrawEventSprite(unsigned int spriteId, unsigned int color, unsigned int layer,
                     const struct ClearTimeSpritePosition *position)
{
    ClearTimeSprite *sprite;
    DR_MODE *first;
    uint32_t *prim;
    ClearTimeSpritePosition xy;
    sprite = g_clearTimeSprites;
    sprite += spriteId & 0xff;
    prim = g_nextPacket;
    first = (DR_MODE *)prim;
    if (sprite->flags & EVENT_SPRITE_ADDITIVE) {
        prim[1] = 0xe100023a;
    } else {
        prim[1] = 0xe100021a;
    }
    prim[0] = PACKET_TAG(prim + 2, 2);
    prim += 2;
    prim[3] = 0x3e080000 | (sprite->v << 8) | sprite->u;
    if (position == CLEAR_TIME_SPRITE_OWN_POSITION) {
        xy.x = sprite->x;
        xy.y = sprite->y;
    } else {
        xy.x = position->x;
        xy.y = position->y;
    }
    prim[2] = *(uint32_t *)&xy;
    prim[4] = sprite->w | (sprite->h << 16);
    if (sprite->flags & EVENT_SPRITE_SEMI_TRANSPARENT) {
        prim[1] = color | 0x66000000;
    } else {
        prim[1] = color | 0x64000000;
    }
    prim[0] = ((uintptr_t)(prim + 5) & 0xffff) | 0x4000000;
    prim += 5;
    addPrims(&g_currentDrawBuffer->orderingTable[layer & 0xff], first, prim - 5);
    g_nextPacket = prim;
}
