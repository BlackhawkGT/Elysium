#ifndef MML2_KLAYMOOR_NINO_STEP_CALLS_H
#define MML2_KLAYMOOR_NINO_STEP_CALLS_H
#include "entity.h"
extern uint8_t g_klaymoorVolleyCounts[8];
uint32_t Klaymoor_NinoRuins_AimAheadOfPlayer(Actor *self);
uint32_t Klaymoor_StepAngle(Actor *self, int delta, int maxStep);
uint32_t AddClampedDelta(Actor *self, int delta, int maxStep);
#endif
