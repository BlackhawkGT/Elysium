#ifndef MML2_SERA_SECOND_FORM_CALLS_H
#define MML2_SERA_SECOND_FORM_CALLS_H

struct Actor;

void SeraSecondForm_ApproachHeight(struct Actor *self, int targetHeight, int speed);

void SeraSecondForm_TurnTowardPlayer(struct Actor *self, int maxTurn);

#endif
