#include "johnny_defense_platform_paths.h"

/* 0x80104C34 in DAT/ST15T.BIN and DAT/ST16T.BIN; x, z */
int16_t g_johnnyDefensePlatformPathTargets0[3][2] = {
    /* 0 */ { 1696, -2176 },
    /* 1 */ { 1664, 0 },
    /* 2 */ { 1696, 2176 },
};

/* 0x80104C40 in DAT/ST15T.BIN and DAT/ST16T.BIN; x, y, z (16.16) */
EntityPosition g_johnnyDefensePlatformPathPoints0[3] = {
    /* 0 */ { { 134217728 }, { -138412032 }, { -167772160 } },
    /* 1 */ { { 134217728 }, { -138412032 }, { 0 } },
    /* 2 */ { { 134217728 }, { -138412032 }, { 167772160 } },
};

/* 0x80104C64 in DAT/ST15T.BIN and DAT/ST16T.BIN; x, z */
int16_t g_johnnyDefensePlatformPathTargets1[2][2] = {
    /* 0 */ { -2048, 1536 },
    /* 1 */ { -2048, -1536 },
};

/* 0x80104C6C in DAT/ST15T.BIN and DAT/ST16T.BIN; x, y, z (16.16) */
EntityPosition g_johnnyDefensePlatformPathPoints1[2] = {
    /* 0 */ { { -134217728 }, { -142606336 }, { 100663296 } },
    /* 1 */ { { -134217728 }, { -142606336 }, { -100663296 } },
};

/* 0x80104C84 in DAT/ST15T.BIN and DAT/ST16T.BIN */
JohnnyDefensePlatformPath g_johnnyDefensePlatformPaths[2] = {
    { 3, g_johnnyDefensePlatformPathTargets0, g_johnnyDefensePlatformPathPoints0 },
    { 2, g_johnnyDefensePlatformPathTargets1, g_johnnyDefensePlatformPathPoints1 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_johnny_5_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_johnnyDefensePlatformPathPoints0, sizeof(g_johnnyDefensePlatformPathPoints0)},
    {"DAT/ST15T.BIN", (void *)&g_johnnyDefensePlatformPathPoints1, sizeof(g_johnnyDefensePlatformPathPoints1)},
    {"DAT/ST15T.BIN", (void *)&g_johnnyDefensePlatformPathTargets0, sizeof(g_johnnyDefensePlatformPathTargets0)},
    {"DAT/ST15T.BIN", (void *)&g_johnnyDefensePlatformPathTargets1, sizeof(g_johnnyDefensePlatformPathTargets1)},
    {"DAT/ST15T.BIN", (void *)&g_johnnyDefensePlatformPaths, sizeof(g_johnnyDefensePlatformPaths)},
    {"DAT/ST16T.BIN", (void *)&g_johnnyDefensePlatformPathPoints0, sizeof(g_johnnyDefensePlatformPathPoints0)},
    {"DAT/ST16T.BIN", (void *)&g_johnnyDefensePlatformPathPoints1, sizeof(g_johnnyDefensePlatformPathPoints1)},
    {"DAT/ST16T.BIN", (void *)&g_johnnyDefensePlatformPathTargets0, sizeof(g_johnnyDefensePlatformPathTargets0)},
    {"DAT/ST16T.BIN", (void *)&g_johnnyDefensePlatformPathTargets1, sizeof(g_johnnyDefensePlatformPathTargets1)},
    {"DAT/ST16T.BIN", (void *)&g_johnnyDefensePlatformPaths, sizeof(g_johnnyDefensePlatformPaths)},
    {0},
};
