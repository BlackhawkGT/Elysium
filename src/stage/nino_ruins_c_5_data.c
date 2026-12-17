#include "scalar_types.h"
#include "stage_data.h"

/* 0x800FC8BC */
BubblePlacement g_ninoRuinsCArea1BubblePlacements[3] = {
    { 0, 0, 0, 0, 0, 15, 7 },
    { 0, 0, 0, 0, 0, 7, 4 },
    { -384, -112, 1152, 16, 56, 15, 16 },
};

/* 0x800FC8DC */
BubblePlacement g_ninoRuinsCArea2BubblePlacements[8] = {
    { 128, -288, 1536, 16, 112, 31, 7 }, { 128, -384, 1440, 20, 112, 31, 7 }, { 128, -384, 1632, 12, 112, 31, 7 },
    { 128, -480, 1536, 16, 112, 31, 7 }, { 864, -288, 1536, 48, 112, 31, 7 }, { 864, -384, 1440, 44, 112, 31, 7 },
    { 864, -384, 1632, 52, 112, 31, 7 }, { 864, -480, 1536, 48, 112, 31, 7 },
};

/* 0x800FC92C */
BubblePlacement g_ninoRuinsCArea5BubblePlacements[3] = {
    { -128, -16, 128, 0, 64, 15, 15 },
    { -128, -16, 128, 0, 64, 7, 7 },
    { -128, -16, 128, 0, 64, 7, 7 },
};

/* 0x800FC94C */
BubblePlacement g_ninoRuinsCArea7BubblePlacements[3] = {
    { 128, -192, 640, 0, 64, 15, 15 },
    { 128, -192, 640, 0, 64, 15, 7 },
    { -128, -16, 128, 0, 64, 7, 7 },
};

/* 0x800FC96C */
BubblePlacement g_ninoRuinsCArea8BubblePlacements[3] = {
    { -1408, -112, 352, 0, 64, 15, 7 },
    { -1408, -112, 352, 0, 64, 15, 3 },
    { -1408, -112, 352, 0, 64, 7, 3 },
};

/* 0x800FC98C */
BubblePlacement g_ninoRuinsCArea9BubblePlacements[3] = {
    { 128, -16, 128, 0, 64, 15, 7 },
    { 2944, -96, 128, 48, 64, 15, 3 },
    { 2944, -96, 128, 48, 64, 7, 7 },
};

/* 0x800FC9AC */
BubblePlacement g_ninoRuinsCArea12BubblePlacements[2] = {
    { 128, -16, -384, 0, 64, 15, 7 },
    { 1152, -16, 384, 0, 0, 15, 15 },
};

/* 0x800FC9C0 */
BubblePlacement g_ninoRuinsCArea13BubblePlacements[8] = {
    { 512, -288, 864, 32, 112, 31, 7 }, { 416, -384, 864, 36, 112, 31, 7 }, { 608, -384, 864, 28, 112, 31, 7 },
    { 512, -480, 864, 32, 112, 31, 7 }, { 512, -288, 160, 0, 112, 31, 7 },  { 416, -384, 160, -4, 112, 31, 7 },
    { 608, -384, 160, 4, 112, 31, 7 },  { 512, -480, 160, 0, 112, 31, 7 },
};

/* 0x800FCA10 */
BubblePlacement g_ninoRuinsCArea14BubblePlacements[9] = {
    { -384, -16, -640, 0, 32, 15, 10 }, { -384, -112, -640, 0, 32, 15, 10 }, { -384, -192, -640, 0, 32, 15, 10 },
    { -128, -16, -640, 0, 32, 15, 10 }, { -128, -112, -640, 0, 32, 15, 10 }, { -128, -192, -640, 0, 32, 15, 10 },
    { 128, -16, -640, 0, 32, 15, 10 },  { 128, -112, -640, 0, 32, 15, 10 },  { 128, -192, -640, 0, 32, 15, 10 },
};

/* 0x800FCA6C */
BubblePlacement g_ninoRuinsCNoBubblePlacements[1] = {
    { 0, 0, 0, 0, 0, 0, -1 },
};

/* 0x800FCA78 */
BubblePlacement *g_ninoRuinsCUnderwaterBubblePlacements[16] = {
    g_ninoRuinsCNoBubblePlacements,     g_ninoRuinsCArea1BubblePlacements,  g_ninoRuinsCArea2BubblePlacements,
    g_ninoRuinsCNoBubblePlacements,     g_ninoRuinsCNoBubblePlacements,     g_ninoRuinsCArea5BubblePlacements,
    g_ninoRuinsCNoBubblePlacements,     g_ninoRuinsCArea7BubblePlacements,  g_ninoRuinsCArea8BubblePlacements,
    g_ninoRuinsCArea9BubblePlacements,  g_ninoRuinsCNoBubblePlacements,     g_ninoRuinsCNoBubblePlacements,
    g_ninoRuinsCArea12BubblePlacements, g_ninoRuinsCArea13BubblePlacements, g_ninoRuinsCArea14BubblePlacements,
    g_ninoRuinsCNoBubblePlacements,
};

/* 0x800FCAB8 */
signed char g_ninoRuinsCUnderwaterBubblePlacementCounts[16] = {
    1, 3, 8, 1, 1, 3, 1, 3, 3, 3, 1, 1, 2, 8, 9, 1,
};
