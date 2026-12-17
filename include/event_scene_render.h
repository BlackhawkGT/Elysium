#ifndef MML2_EVENT_SCENE_RENDER_H
#define MML2_EVENT_SCENE_RENDER_H

#include "scalar_types.h"

typedef struct EventSprite {
    short x, y;
    uint8_t u, v, h, w, flags, pad;
} EventSprite;

typedef struct EventSpritePosition {
    short x, y;
} EventSpritePosition;

/* Draws the sprite where its own table entry places it. */
#define EVENT_SPRITE_OWN_POSITION ((EventSpritePosition *)-1)

extern EventSprite g_eventSprites[];

#endif
