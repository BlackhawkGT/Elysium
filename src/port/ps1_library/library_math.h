#pragma once
/* The BIOS's random numbers, and the projection as the geometry chip works it out */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The BIOS's rand and srand (its functions A(2Fh) and A(30h)) */
int Ps1Rand(void);
void Ps1Srand(unsigned int seed);
unsigned int Ps1RandomSeed(void);

/* H / depth in 16.16 fixed point, at most 0x1FFFF, as the PS1's projection divides */
uint32_t ProjectionDivide(uint32_t h, uint32_t depth);
/* A point already turned and moved, put on the screen with the PS1's rounding and limits. Writes the whole pixels
   (x | y << 16) to `screen` and returns the flag the PS1 gives with it. */
uint32_t ProjectScreenPoint(int x, int y, int z, int h, int centerX, int centerY, uint32_t *screen);

#ifdef __cplusplus
}
#endif
