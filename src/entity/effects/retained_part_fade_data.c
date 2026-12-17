#include "state_tables.h"

/* 0x800FA15C */
signed char g_klaymoorPartFadeStarts[16] = {
    18, 18, 16, 18, 19, 20, 18, 20, 20, 22, 24, 26, 22, 24, 26, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_retained_part_fade_data[] = {
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorPartFadeStarts, sizeof(g_klaymoorPartFadeStarts)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorPartFadeStarts, sizeof(g_klaymoorPartFadeStarts)},
    {0},
};
