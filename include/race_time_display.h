#ifndef MML2_RACE_TIME_DISPLAY_H
#define MML2_RACE_TIME_DISPLAY_H

#include "entity.h"

/* The fourth glyph is animated: it shows glyphFrame (0 to 2) and moves on every other frame. */
typedef struct ElapsedTimeDisplayData {
    uint8_t frameTimer;
    uint8_t glyphFrame;
    uint8_t _02[6];
} ElapsedTimeDisplayData;

#define ELAPSED_TIME_DISPLAY_DATA(e) ((ElapsedTimeDisplayData *)&(e)->data)

/* Screen position and size words of the five elapsed-time glyphs, in pairs. */
extern uint32_t g_elapsedTimeGlyphs[10];

void DrawElapsedTime(SmallEntity *display, uint32_t frames);
void UpdateElapsedTimeDisplay(SmallEntity *display);

#endif
