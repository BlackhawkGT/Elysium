#include "auto_nav.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F0A0C in DAT/ST21T.BIN */
AutoNavMarker g_calbaniaPlainsAEarlyAutoNavExits[16] = {
    { 0xB6B30023, 0, 0 }, { 0x713F0022, 0, 0 }, { 0xBE8A0120, -576, -160 }, { 33, -1312, 1920 },
    { 35, 1600, 224 },    { 0x4A90001F, 0, 0 }, { 34, -4864, -1792 },       { 48, 6400, -576 },
    { 32, 354, 8000 },    { 32, 3840, -5376 },  { 34, -3840, 4352 },        { 31, 9984, 14592 },
    { 33, 14080, 768 },   { 79, -10496, 9776 }, { 260, 208, 4864 },         { 32, -3328, 5376 },
};

/* 0x800F0A8C in DAT/ST21T.BIN */
AutoNavMarker g_calbaniaPlainsALateAutoNavExits[16] = {
    { 0x4A84001F, 0, 0 }, { 0x713F0022, 0, 0 }, { 0xBE8A0120, -576, -160 }, { 33, -1312, 1920 },
    { 35, 1600, 224 },    { 0x4A90001F, 0, 0 }, { 260, 208, -2304 },        { 34, -4864, -1792 },
    { 48, 6400, -576 },   { 32, 354, 8000 },    { 32, 3840, -5376 },        { 34, -3840, 4352 },
    { 31, 9984, 14592 },  { 33, 14080, 768 },   { 79, -10496, 9776 },       { 32, -3328, 5376 },
};

/* 0x800F0B0C in DAT/ST21T.BIN */
uint32_t g_calbaniaPlainsAEarlyAutoNavAreas[10] = {
    0x1000104, 0x101004F, 0x3020020, 0x1050030, 0x206101F, 0x1081120, 0x2091021, 0x30B1022, 0x20E1023, 0x7D0FFFF,
};

/* 0x800F0B34 in DAT/ST21T.BIN */
uint32_t g_calbaniaPlainsALateAutoNavAreas[10] = {
    0x1000104, 0x101004F, 0x3020020, 0x1051030, 0x306101F, 0x1091120, 0x20A1021, 0x30C1022, 0x10F1023, 0x7D0FFFF,
};
