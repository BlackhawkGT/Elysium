#include "auto_nav.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F0590 in DAT/ST2AT.BIN */
AutoNavMarker g_kimotomaEarlyAutoNavExits[50] = {
    { 0xBEAC0048, 0, 0 },  { 0xC46A0148, 0, 0 },  { 0x537D023C, 0, 0 },   { 0x80760029, 256, -3424 },
    { 42, -1280, 4192 },   { 43, 1536, 4192 },    { 1084, 256, 4208 },    { 297, 0, 4064 },
    { 328, 0, -4192 },     { 297, 1024, -608 },   { 298, -1024, 1120 },   { 554, 256, 1104 },
    { 810, -768, -80 },    { 42, 256, -1632 },    { 1066, 1104, 1280 },   { 59, 256, 1632 },
    { 42, 128, -464 },     { 42, 128, 464 },      { 298, -528, 768 },     { 297, -512, -608 },
    { 299, 96, 256 },      { 43, -3648, -1024 },  { 555, -2480, 768 },    { 811, 2456, 1280 },
    { 44, 4672, -768 },    { 299, -472, 256 },    { 811, 464, 636 },      { 299, 1488, 256 },
    { 555, -1488, 256 },   { 299, -608, 0 },      { 298, 256, -4192 },    { 315, -1792, 4192 },
    { 59, 256, -1632 },    { 60, 2144, 256 },     { 315, -3744, 1536 },   { 316, 3744, 1024 },
    { 60, -3744, 1024 },   { 572, 3072, -2720 },  { 38, 0, 0 },           { 316, -2048, 4256 },
    { 828, -2048, -4256 }, { 572, -512, 4256 },   { 1084, -1536, -4256 }, { 297, 0, -2752 },
    { 828, 0, 2720 },      { 260, 2816, -1744 },  { 328, 256, -256 },     { 41, -1792, 6400 },
    { 72, 11520, -768 },   { 80, -14080, -9264 },
};

/* 0x800F0720 in DAT/ST2AT.BIN */
AutoNavMarker g_kimotomaLateAutoNavExits[50] = {
    { 0x637D033C, 0, 0 },  { 0xC46A0148, 0, 0 },  { 0x537D023C, 0, 0 }, { 0x80760029, 256, -3424 },
    { 42, -1280, 4192 },   { 43, 1536, 4192 },    { 1084, 256, 4208 },  { 297, 0, 4064 },
    { 328, 0, -4192 },     { 297, 1024, -608 },   { 298, -1024, 1120 }, { 554, 256, 1104 },
    { 810, -768, -80 },    { 42, 256, -1632 },    { 1066, 1104, 1280 }, { 59, 256, 1632 },
    { 42, 128, -464 },     { 42, 128, 464 },      { 298, -528, 768 },   { 297, -512, -608 },
    { 299, 96, 256 },      { 43, -3648, -1024 },  { 555, -2480, 768 },  { 811, 2456, 1280 },
    { 44, 4672, -768 },    { 299, -472, 256 },    { 811, 464, 636 },    { 299, 1488, 256 },
    { 555, -1488, 256 },   { 299, -608, 0 },      { 298, 256, -4192 },  { 315, -1792, 4192 },
    { 59, 256, -1632 },    { 60, 2144, 256 },     { 315, -3744, 1536 }, { 316, 3744, 1024 },
    { 60, -3744, 1024 },   { 572, 3072, -2720 },  { 38, 0, 0 },         { 316, -2048, 4256 },
    { 828, -2048, -4256 }, { 260, 208, 256 },     { 572, -512, 4256 },  { 1084, -1536, -4256 },
    { 297, 0, -2752 },     { 828, 0, 2720 },      { 328, 256, -256 },   { 41, -1792, 6400 },
    { 72, 11520, -768 },   { 80, -14080, -9264 },
};

/* 0x800F08B0 in DAT/ST2AT.BIN */
uint32_t g_kimotomaEarlyAutoNavAreas[25] = {
    0x1000104, 0x1010050, 0x1020026, 0x4030129, 0x2071029, 0x409102A, 0x30D112A, 0x110122A, 0x111132A,
    0x112142A, 0x213102B, 0x415112B, 0x219122B, 0x21B132B, 0x11D102C, 0x21E103B, 0x220113B, 0x222103C,
    0x224113C, 0x326123C, 0x229133C, 0x22B143C, 0x22D1048, 0x32F1148, 0x7E0FFFF,
};

/* 0x800F0914 in DAT/ST2AT.BIN */
uint32_t g_kimotomaLateAutoNavAreas[25] = {
    0x1000104, 0x1010050, 0x1020026, 0x4030129, 0x2071029, 0x409102A, 0x30D112A, 0x110122A, 0x111132A,
    0x112142A, 0x213102B, 0x415112B, 0x219122B, 0x21B132B, 0x11D102C, 0x21E103B, 0x220113B, 0x222103C,
    0x224113C, 0x326123C, 0x329133C, 0x22C143C, 0x12E1048, 0x32F1148, 0x7E0FFFF,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_kimotoma_auto_nav_data[] = {
    {"DAT/ST2AT.BIN", (void *)&g_kimotomaEarlyAutoNavAreas, sizeof(g_kimotomaEarlyAutoNavAreas)},
    {"DAT/ST2AT.BIN", (void *)&g_kimotomaEarlyAutoNavExits, sizeof(g_kimotomaEarlyAutoNavExits)},
    {"DAT/ST2AT.BIN", (void *)&g_kimotomaLateAutoNavAreas, sizeof(g_kimotomaLateAutoNavAreas)},
    {"DAT/ST2AT.BIN", (void *)&g_kimotomaLateAutoNavExits, sizeof(g_kimotomaLateAutoNavExits)},
    {"DAT/ST2BT.BIN", (void *)&g_kimotomaEarlyAutoNavAreas, sizeof(g_kimotomaEarlyAutoNavAreas)},
    {"DAT/ST2BT.BIN", (void *)&g_kimotomaEarlyAutoNavExits, sizeof(g_kimotomaEarlyAutoNavExits)},
    {"DAT/ST2BT.BIN", (void *)&g_kimotomaLateAutoNavAreas, sizeof(g_kimotomaLateAutoNavAreas)},
    {"DAT/ST2BT.BIN", (void *)&g_kimotomaLateAutoNavExits, sizeof(g_kimotomaLateAutoNavExits)},
    {"DAT/ST2CT.BIN", (void *)&g_kimotomaEarlyAutoNavAreas, sizeof(g_kimotomaEarlyAutoNavAreas)},
    {"DAT/ST2CT.BIN", (void *)&g_kimotomaEarlyAutoNavExits, sizeof(g_kimotomaEarlyAutoNavExits)},
    {"DAT/ST2CT.BIN", (void *)&g_kimotomaLateAutoNavAreas, sizeof(g_kimotomaLateAutoNavAreas)},
    {"DAT/ST2CT.BIN", (void *)&g_kimotomaLateAutoNavExits, sizeof(g_kimotomaLateAutoNavExits)},
    {"DAT/ST3BT.BIN", (void *)&g_kimotomaEarlyAutoNavAreas, sizeof(g_kimotomaEarlyAutoNavAreas)},
    {"DAT/ST3BT.BIN", (void *)&g_kimotomaEarlyAutoNavExits, sizeof(g_kimotomaEarlyAutoNavExits)},
    {"DAT/ST3BT.BIN", (void *)&g_kimotomaLateAutoNavAreas, sizeof(g_kimotomaLateAutoNavAreas)},
    {"DAT/ST3BT.BIN", (void *)&g_kimotomaLateAutoNavExits, sizeof(g_kimotomaLateAutoNavExits)},
    {0},
};
