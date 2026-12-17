#ifndef MML2_MANDA_QUIZ_DATA_H
#define MML2_MANDA_QUIZ_DATA_H

#include "scalar_types.h"
#include "message_window.h"

extern uint8_t g_quizAnswers[];
extern uint8_t g_quizCourse1Questions[80];
extern uint8_t g_quizCourse2Questions[80];
extern uint8_t g_quizCourse3Questions[160];
extern uint8_t g_quizMarathonQuestions[1600];
extern uint16_t g_quizPrizeFlags[2][4];
extern uint8_t g_quizQuestionLeadIns[40][4];
extern uint32_t g_mandaEvent2BMessages[];

void MandaEvent2B_BuildScreenPacket(short x, short y, short correct);
void MandaEvent2B_DrawNumber(short value);

#endif
