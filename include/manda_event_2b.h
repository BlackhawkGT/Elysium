#ifndef MML2_MANDA_EVENT_2B_H
#define MML2_MANDA_EVENT_2B_H

#include "manda_quiz_spawns.h"
#include "scene_script.h"
#include "event_timeline.h"

typedef union QuizSessionWords {
    QuizSession session;
    struct {
        uint8_t courseAndQuestionSet[4];
        int32_t steps;
        uint32_t questionStatus;
        uint8_t remainder[sizeof(QuizSession) - 12];
    } reset;
} QuizSessionWords;

extern SceneWord g_mandaEvent2BCameraScript[19];
extern EventStep g_mandaEvent2BTimeline[2];

#endif
