#ifndef MML2_MAIN_DISC_BUFFERED_SECTORS_H
#define MML2_MAIN_DISC_BUFFERED_SECTORS_H
#include "main_disc_sector_memory.h"
#include "main_disc_buffers.h"
#include "game_globals.h"
#include "game_macros.h"
typedef union MainBufferedDiscSector {
    MainDiscSector sector;
    struct {
        uint8_t _00[0x10];
        uint8_t buffer;
    } plain;
    struct {
        uint8_t _00[0x14];
        uint8_t buffer;
    } compressed;
} MainBufferedDiscSector;
#endif
