/* The BIOS's random numbers and the projection, calculated with the PS1's rounding and limits */

#include <stdint.h>
#ifdef _MSC_VER
#include <intrin.h>
#endif

#include "ps1_library/library_math.h"

/* Random numbers as the PS1's BIOS gives them (its rand, function A(2Fh)). Unseeded they run on from 0x24040001, where
   a console leaves the seed when a game starts. */
static uint32_t g_biosRandomSeed = 0x24040001;

int Ps1Rand(void)
{
    g_biosRandomSeed = g_biosRandomSeed * 0x41C64E6Du + 0x3039u;
    return (int)((g_biosRandomSeed >> 16) & 0x7FFF);
}

void Ps1Srand(unsigned int seed)
{
    g_biosRandomSeed = seed;
}

/* The chip's table as nocash gives it (psx-spx), (0x40000 / (0x100 + i) + 1) / 2 - 0x101 for i from 0 to 256 and
   never below 0 */
static const uint8_t g_reciprocalTable[257] = {
    255, 253, 251, 249, 247, 245, 243, 241, 239, 238, 236, 234, 232, 230, 228, 227,
    225, 223, 221, 220, 218, 216, 214, 213, 211, 209, 208, 206, 205, 203, 201, 200,
    198, 197, 195, 193, 192, 190, 189, 187, 186, 184, 183, 181, 180, 178, 177, 176,
    174, 173, 171, 170, 169, 167, 166, 164, 163, 162, 160, 159, 158, 156, 155, 154,
    153, 151, 150, 149, 148, 146, 145, 144, 143, 141, 140, 139, 138, 137, 135, 134,
    133, 132, 131, 130, 129, 127, 126, 125, 124, 123, 122, 121, 120, 119, 117, 116,
    115, 114, 113, 112, 111, 110, 109, 108, 107, 106, 105, 104, 103, 102, 101, 100,
     99,  98,  97,  96,  95,  94,  93,  93,  92,  91,  90,  89,  88,  87,  86,  85,
     84,  83,  83,  82,  81,  80,  79,  78,  77,  77,  76,  75,  74,  73,  72,  72,
     71,  70,  69,  68,  67,  67,  66,  65,  64,  63,  63,  62,  61,  60,  60,  59,
     58,  57,  57,  56,  55,  54,  54,  53,  52,  51,  51,  50,  49,  49,  48,  47,
     46,  46,  45,  44,  44,  43,  42,  42,  41,  40,  40,  39,  38,  38,  37,  36,
     36,  35,  34,  34,  33,  32,  32,  31,  30,  30,  29,  29,  28,  27,  27,  26,
     25,  25,  24,  24,  23,  22,  22,  21,  21,  20,  20,  19,  18,  18,  17,  17,
     16,  15,  15,  14,  14,  13,  13,  12,  12,  11,  10,  10,   9,   9,   8,   8,
      7,   7,   6,   6,   5,   5,   4,   4,   3,   3,   2,   2,   1,   1,   0,   0,
      0,
};

/* A first guess from a table is refined twice. The table and the steps follow nocash's description (psx-spx). */
uint32_t ProjectionDivide(uint32_t h, uint32_t depth)
{
    uint32_t n, d, u;
    int shift = 0;
    /* How far the depth's top bit lies under bit 15 */
#ifdef _MSC_VER
    {
        unsigned long top;
        _BitScanReverse(&top, depth);
        shift = 15 - (int)top;
    }
#else
    shift = __builtin_clz(depth) - 16;
#endif
    n = h << shift;
    d = depth << shift;
    u = g_reciprocalTable[(d - 0x7FC0) >> 7] + 0x101;
    d = (0x2000080 - d * u) >> 8;
    d = (0x0000080 + d * u) >> 8;
    n = (uint32_t)(((unsigned long long)n * d + 0x8000) >> 16);
    return n > 0x1FFFF ? 0x1FFFF : n;
}

/* The PS1's perspective projection, worked out as its geometry chip does it. It rounds down, divides with its own
   reciprocal table and flags any point it can't place (closer than half the projection distance, or so far to the side
   that its registers overflow). */
uint32_t ProjectScreenPoint(int x, int y, int z, int h, int centerX, int centerY, uint32_t *screen)
{
    uint32_t flag = 0, n;
    int depth = z;
    int64_t screenX, screenY;
    /* The PS1 multiplies 16-bit x and y values and divides by a 16-bit depth (0 to 0xFFFF) */
    if (x < -0x8000 || x > 0x7FFF) {
        x = x < 0 ? -0x8000 : 0x7FFF;
        flag |= 1u << 24;
    }
    if (y < -0x8000 || y > 0x7FFF) {
        y = y < 0 ? -0x8000 : 0x7FFF;
        flag |= 1u << 23;
    }
    if (z < -0x8000 || z > 0x7FFF) {
        flag |= 1u << 22;
    }
    if (depth < 0 || depth > 0xFFFF) {
        depth = depth < 0 ? 0 : 0xFFFF;
        flag |= 1u << 18;
    }
    if ((uint32_t)h < (uint32_t)depth * 2) {
        n = ProjectionDivide((uint32_t)h & 0xFFFF, (uint32_t)depth);
    } else {
        n = 0x1FFFF;
        flag |= 1u << 17;
    }
    /* As a signed number (n is at most 0x1FFFF) each of these takes a single multiply */
    screenX = (int64_t)(int32_t)n * x + ((int64_t)centerX << 16);
    screenY = (int64_t)(int32_t)n * y + ((int64_t)centerY << 16);
    if (screenX > 0x7FFFFFFF || screenY > 0x7FFFFFFF) {
        flag |= 1u << 16;
    }
    if (screenX < -(int64_t)0x80000000 || screenY < -(int64_t)0x80000000) {
        flag |= 1u << 15;
    }
    screenX >>= 16;
    screenY >>= 16;
    if (screenX < -0x400 || screenX > 0x3FF) {
        screenX = screenX < 0 ? -0x400 : 0x3FF;
        flag |= 1u << 14;
    }
    if (screenY < -0x400 || screenY > 0x3FF) {
        screenY = screenY < 0 ? -0x400 : 0x3FF;
        flag |= 1u << 13;
    }
    /* Bit 31, the error bit games test, is set by any of these except bit 22 (z past 16 bits) */
    if (flag & 0x7F87E000) {
        flag |= 0x80000000;
    }
    *screen = (uint16_t)screenX | (uint32_t)(uint16_t)screenY << 16;
    return flag;
}

/* For traces */
unsigned int Ps1RandomSeed(void)
{
    return g_biosRandomSeed;
}
