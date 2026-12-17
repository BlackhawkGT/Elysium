#ifndef MML2_GAME_RECORDS_H
#define MML2_GAME_RECORDS_H

#include "scalar_types.h"
#include "struct_copies.h"

typedef struct SpinningPlatformAnchor {
    short x;
    short y;
    short z;
    short heading;
} SpinningPlatformAnchor;

/* UpdateSpawners shifts the word up by 16 bits each frame, so the high half holds last frame's claims. */
typedef union AttackClaimFlags {
    uint32_t word;
    struct {
        uint16_t current;
        uint16_t previous;
    } frames;
    uint8_t bytes[4];
} AttackClaimFlags;

#endif
