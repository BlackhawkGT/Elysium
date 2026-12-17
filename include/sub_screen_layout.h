#ifndef MML2_SUB_SCREEN_LAYOUT_H
#define MML2_SUB_SCREEN_LAYOUT_H
#include "scalar_types.h"
typedef struct MenuLayout {
    uint8_t w, h, mode, pad;
    uint16_t idx, tp;
    uint32_t tbl[231];
    uint8_t map[30][40];
} MenuLayout;
extern MenuLayout g_menuLayout;
extern MenuLayout g_menuLayoutJapanese;
static __inline uint32_t PackMessagePos(short x, short y, short col)
{
    return (col << 19) | ((y & 0x1ff) << 10) | (x & 0x3ff);
}
#endif
