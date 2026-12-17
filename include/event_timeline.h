#ifndef MML2_EVENT_TIMELINE_H
#define MML2_EVENT_TIMELINE_H

#include "scalar_types.h"

typedef struct EventStep {
    uint8_t part;
    uint8_t cue;
    int16_t frames;
    void (*run)();
} EventStep;

/* The step lasts until the event's code moves the timeline on (AdvanceEventSceneCue). */
#define EVENT_UNTIL_TOLD (-1)

#define EVENT_STEP(part, cue, frames, run) { part, cue, frames, run }

#define EVENT_END { 0xFF, 0, 0, 0 }

#endif
