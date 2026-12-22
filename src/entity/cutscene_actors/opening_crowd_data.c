#include "collision_shape.h"
#include "game_globals.h"
#include "state_tables.h"

/* 0x800F14F0 */
CollisionShape g_openingCrowdStage02CollisionShape = { -8, 8, -8, 8, -8, 8 };

/* 0x800F5F78 */
OpeningCrowdStage03Placement g_openingCrowdStage03Placements0[15] = {
    /* 0 */ { 0, { 0 }, 500, 1100 },
    /* 1 */ { 7, { 0 }, 150, 1000 },
    /* 2 */ { 6, { 0 }, -200, 1000 },
    /* 3 */ { 1, { 0 }, -550, 1100 },
    /* 4 */ { 2, { 0 }, 400, 750 },
    /* 5 */ { 5, { 0 }, 50, 750 },
    /* 6 */ { 4, { 0 }, -350, 750 },
    /* 7 */ { 3, { 0 }, 350, 500 },
    /* 8 */ { 0, { 0 }, 0, 500 },
    /* 9 */ { 1, { 0 }, -400, 500 },
    /* 10 */ { 2, { 0 }, 350, 250 },
    /* 11 */ { 4, { 0 }, -350, 250 },
    /* 12 */ { 5, { 0 }, 250, 0 },
    /* 13 */ { 6, { 0 }, -200, 0 },
    /* 14 */ { 3, { 0 }, 0, -200 },
};

/* 0x800F5FF0 */
OpeningCrowdStage03Placement g_openingCrowdStage03Placements1[4] = {
    /* 0 */ { 0, { 0 }, 500, 1100 },
    /* 1 */ { 7, { 0 }, 150, 1000 },
    /* 2 */ { 6, { 0 }, -200, 1000 },
    /* 3 */ { 1, { 0 }, -550, 1100 },
};

/* 0x800F6010 */
OpeningCrowdStage03Placement g_openingCrowdStage03Placements2[12] = {
    /* 0 */ { 0, { 0 }, 628, 504 },
    /* 1 */ { 2, { 0 }, 488, 348 },
    /* 2 */ { 1, { 0 }, 84, 256 },
    /* 3 */ { 4, { 0 }, 928, 100 },
    /* 4 */ { 3, { 0 }, 508, 152 },
    /* 5 */ { 5, { 0 }, 312, -316 },
    /* 6 */ { 6, { 0 }, 524, -240 },
    /* 7 */ { 3, { 0 }, 1780, -704 },
    /* 8 */ { 4, { 0 }, 740, -208 },
    /* 9 */ { 5, { 0 }, 652, -1088 },
    /* 10 */ { 6, { 0 }, 460, 528 },
    /* 11 */ { 7, { 0 }, 268, 368 },
};

/* 0x800F6070 */
OpeningCrowdStage03Placement g_openingCrowdStage03Placements3[15] = {
    /* 0 */ { 3, { 0 }, 638, 452 },
    /* 1 */ { 0, { 0 }, 280, 372 },
    /* 2 */ { 1, { 0 }, -128, 452 },
    /* 3 */ { 2, { 0 }, 982, 34 },
    /* 4 */ { 4, { 0 }, -342, 82 },
    /* 5 */ { 5, { 0 }, 650, 8 },
    /* 6 */ { 6, { 0 }, 296, -272 },
    /* 7 */ { 7, { 0 }, -8, -200 },
    /* 8 */ { 4, { 0 }, 524, -240 },
    /* 9 */ { 5, { 0 }, 1396, -616 },
    /* 10 */ { 6, { 0 }, 888, -384 },
    /* 11 */ { 7, { 0 }, 580, -624 },
    /* 12 */ { 0, { 0 }, -396, -664 },
    /* 13 */ { 1, { 0 }, -76, -1008 },
    /* 14 */ { 2, { 0 }, 180, -840 },
};

/* 0x800F60E8 */
OpeningCrowdStage03Placement g_openingCrowdStage03Placements4[9] = {
    /* 0 */ { 0, { 0 }, 480, 252 },
    /* 1 */ { 1, { 0 }, 232, 156 },
    /* 2 */ { 6, { 0 }, 168, -192 },
    /* 3 */ { 2, { 0 }, 894, 34 },
    /* 4 */ { 3, { 0 }, -318, 82 },
    /* 5 */ { 5, { 0 }, 610, -72 },
    /* 6 */ { 6, { 0 }, -114, -6 },
    /* 7 */ { 4, { 0 }, 286, -206 },
    /* 8 */ { 0, { 0 }, 14, 34 },
};

/* 0x800F6130 */
OpeningCrowdStage03Placement g_openingCrowdStage03Placements5[10] = {
    /* 0 */ { 0, { 0 }, 332, -212 },
    /* 1 */ { 7, { 0 }, 198, 56 },
    /* 2 */ { 6, { 0 }, -368, -144 },
    /* 3 */ { 1, { 0 }, -318, 324 },
    /* 4 */ { 2, { 0 }, -312, 46 },
    /* 5 */ { 5, { 0 }, 218, 454 },
    /* 6 */ { 3, { 0 }, 674, 254 },
    /* 7 */ { 4, { 0 }, 418, 486 },
    /* 8 */ { 0, { 0 }, 98, -66 },
    /* 9 */ { 1, { 0 }, -262, 342 },
};

/* 0x800F6180 */
OpeningCrowdStage03Placement *g_openingCrowdStage03Placements[6] = {
    g_openingCrowdStage03Placements0, g_openingCrowdStage03Placements1, g_openingCrowdStage03Placements2,
    g_openingCrowdStage03Placements3, g_openingCrowdStage03Placements4, g_openingCrowdStage03Placements5,
};

/* 0x800F5F6C */
CollisionShape g_openingCrowdStage03CollisionShape = { -8, 8, -8, 8, -8, 8 };
