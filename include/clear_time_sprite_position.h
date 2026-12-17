#ifndef MML2_CLEAR_TIME_SPRITE_POSITION_H
#define MML2_CLEAR_TIME_SPRITE_POSITION_H

typedef struct ClearTimeSpritePosition {
    short x, y;
} ClearTimeSpritePosition;

/* Draws the sprite where its own table entry places it. */
#define CLEAR_TIME_SPRITE_OWN_POSITION ((const ClearTimeSpritePosition *)-1)

#endif
