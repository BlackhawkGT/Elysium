#ifndef MML2_WOJIGAIRON_MOVEMENT_H
#define MML2_WOJIGAIRON_MOVEMENT_H

#include "entity.h"
#include "scalar_types.h"

signed char Wojigairon_SetAnimationFromContact(Actor *self, signed char move, uint8_t startFrame);
signed char Wojigairon_FindNearestPoint(Actor *self);
void Wojigairon_SetAnimationAndMove(Actor *self, uint8_t animation, short distance, uint8_t startFrame);
uint8_t Wojigairon_GetTurnStartFrame(Actor *self);
void Wojigairon_SpawnShotAtPlayer(Actor *self);
void Wojigairon_ChooseNextAction(Actor *self);
uint8_t Wojigairon_PickAnimationBySide(Actor *self, uint8_t move, uint8_t startFrame);
void Wojigairon_SaulKadaWindows_SetAnimationAndMove(Actor *self, uint8_t animation, short distance, uint8_t startFrame);

#endif
