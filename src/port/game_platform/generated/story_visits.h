#pragma once
/* For the story tour, made from the game code by tools/make_story_visits.py. It has the visits that show each area in
   each of its story states, and the flags each chapter's own events change, for making a chapter no save holds from
   the one before it. A 0 ends each list of flags. */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Story progress 0 to 18, the world map's location sets (g_worldMapLocations) */
enum { STORY_CHAPTERS = 19 };

typedef struct {
    uint16_t sets[6];
    uint16_t clears[6];
    const char *events; /* the code that leads into this chapter */
} StoryChapter;

typedef struct {
    uint8_t stage, area, story;
    uint16_t flags[4]; /* set on top of the chapter's start */
} StoryVisit;

extern const StoryChapter g_storyChapters[STORY_CHAPTERS];
extern const StoryVisit g_storyVisits[];
extern const int g_storyVisitCount;

#ifdef __cplusplus
}
#endif
