#ifndef MML2_SPINNING_STAR_FLASH_WORK_H
#define MML2_SPINNING_STAR_FLASH_WORK_H

#include "scalar_types.h"

typedef union StarFlashData {
    struct {
        uint16_t frameCount;
        uint16_t size;
        uint16_t sceneCue;
        int16_t spinSpeed;
        uint16_t spinAngle;
        uint8_t unusedRandomByte;
        uint8_t _0B[5];
    } fields;
    uint32_t words[4];
} StarFlashData;

extern StarFlashData *g_starFlashData;

#endif
