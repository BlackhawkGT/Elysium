#pragma once
/* Structs over an entity's data for code that on the PS1 reaches them through one view over several members,
   which lie further apart in 64-bit */
#include <stdint.h>

/* SeraBlackHoleWork's members after the unit's position and extra, which on the PS1 lie in its data */
typedef struct SeraBlackHoleData {
    int16_t ringOffset;
    uint8_t nextRing;
    uint8_t _0F;
    struct Unit *owner;
    uint8_t _14[8];
} SeraBlackHoleData;
#define SERA_BLACK_HOLE_DATA(e) ((SeraBlackHoleData *)&(e)->data)
