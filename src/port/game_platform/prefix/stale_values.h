#pragma once
/* A few entities read stale values the entity before them left in the data area (Sera's pending damage in her
   second form is her cutscene's fade counter). In 64-bit they are kept as the 32-bit layout holds them and
   handed over before the first update. */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Where bytes of an update function's structs lie in the 32-bit and the 64-bit data area, how many, and whether
   they are an address */
typedef struct StaleValuePlace {
    uint8_t place32;
    uint8_t place64;
    uint8_t length;
    uint8_t address;
} StaleValuePlace;

typedef struct StaleValueKind {
    const void *update;
    uint16_t first;
    uint16_t count;
} StaleValueKind;

extern const StaleValuePlace g_staleValuePlaces[];
extern const StaleValueKind g_staleValueKinds[];
extern const int g_staleValueKindCount;

/* Keeps what the entity before left in the place an entity is made in */
void KeepStaleValues(const void *entity);
/* Hands an entity the stale values its maker didn't write over, before its first update */
void TakeStaleValues(const void *entity);
/* Forgets them all when the lists are cleared */
void ForgetStaleValues(void);
/* Forgets one place's, when a warp clears it */
void ForgetStaleValuesOf(const void *entity);

#ifdef __cplusplus
}
#endif
