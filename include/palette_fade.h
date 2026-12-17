#ifndef MML2_PALETTE_FADE_H
#define MML2_PALETTE_FADE_H

#include "scalar_types.h"

typedef struct FadeKey {
    uint8_t idx;
    uint8_t flags;
} FadeKey;

typedef struct PaletteFade {
    uint8_t **res;
    uint8_t *cur;
    char step;
    uint8_t count;
    FadeKey from;
    FadeKey to;
    uint8_t dst;
    uint8_t mode;
} PaletteFade;

#define PALETTE_FADE_DATA(e) ((PaletteFade *)&(e)->data)

struct Unit;
typedef void (*PaletteFadeFunc)(struct Unit *self, PaletteFade *fade);

typedef struct PaletteFadeCue {
    FadeKey color;
    uint8_t frames;
    uint8_t next;
} PaletteFadeCue;

#endif
