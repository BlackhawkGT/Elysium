#ifndef MML2_UNDERWATER_BUBBLES_H
#define MML2_UNDERWATER_BUBBLES_H

#include "entity.h"
#include "underwater_bubble_work.h"

typedef union UnderwaterBubbleModel {
    Model model;
    struct {
        uint8_t prefix[offsetof(Model, acceleration)];
        PuffCloud cloud;
    } bubbles;
} UnderwaterBubbleModel;

typedef void (*UnderwaterBubbleStateFunc)(Model *, PuffCloud *);
extern UnderwaterBubbleStateFunc g_underwaterBubblesStates[2];

void DrawUnderwaterBubbles(Model *self, PuffCloud *puffs);

#endif
