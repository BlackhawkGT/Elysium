#ifndef MML2_QUIZ_H
#define MML2_QUIZ_H

#include "scalar_types.h"

typedef struct Quiz {
    uint8_t course;
    uint8_t questionSet;
    uint8_t _02;
    uint8_t _03;
    union {
        struct {
            uint8_t step;
            uint8_t phase;
            union {
                struct {
                    uint8_t subPhase;
                    uint8_t subSubPhase;
                } bytes;
                int16_t subPhases;
            } phases;
        } bytes;
        int32_t steps;
    } progress;
    uint8_t questionCount;
    uint8_t questionNumber;
    uint8_t question;
    uint8_t finished;
    struct SceneObject *host;
    uint8_t hostLines;
    uint8_t wrongAnswers;
    uint8_t prizesWon;
    uint8_t _13;
} Quiz;

#endif
