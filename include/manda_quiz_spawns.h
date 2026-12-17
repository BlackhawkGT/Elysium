#ifndef MML2_MANDA_QUIZ_SPAWNS_H
#define MML2_MANDA_QUIZ_SPAWNS_H

#include "entity_spawn.h"
#include "quiz.h"

extern EntitySpawn g_mandaQuizProps[2];

typedef struct QuizSession {
    Quiz quiz;
    uint16_t returnX;
    uint16_t returnY;
    uint16_t returnZ;
    uint16_t returnHeading;
    uint8_t *residents[3];
} QuizSession;

#endif
