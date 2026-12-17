#ifndef MML2_MODEL_STATE_VIEWS_H
#define MML2_MODEL_STATE_VIEWS_H

#include "entity.h"

typedef union ModelStateWords {
    Model object;
    struct {
        uint8_t _00[8];
        uint32_t stateWord;
    } initialization;
    struct {
        uint8_t _00[0xA];
        uint16_t phasePair;
    } state;
    struct {
        uint8_t _00[offsetof(Model, position.components.x.value)];
        int words[3];
    } position;
} ModelStateWords;

#define MODEL_STATE_DATA(model) ((ModelStateWords *)(model))
#define MODEL_STATE_WORD(model) (MODEL_STATE_DATA(model)->initialization.stateWord)
#define MODEL_PHASE_PAIR(model) (MODEL_STATE_DATA(model)->state.phasePair)

#endif
