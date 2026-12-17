#ifndef MML2_SERA_FIRST_FORM_CALLS_H
#define MML2_SERA_FIRST_FORM_CALLS_H
#include "sera.h"
struct Actor;
struct EventScene;
void SeraFirstForm_BeginSequenceMotion(struct Actor *self, SeraFirstFormData *data);
void SeraFirstForm_StartMotion18(struct Actor *self, SeraFirstFormData *data);
uint32_t SeraFirstForm_FadeInParts(struct Actor *self, SeraFirstFormData *data);
void SeraFirstForm_SpawnScatteredEffects(struct Actor *self);
void SeraFirstForm_SpawnFogFader(struct Actor *self);
void SeraFirstForm_TurnTowardPlayer(struct Actor *self, SeraFirstFormData *data, int maxTurn);
void SeraFirstForm_SpawnTimedSeraLightTrail(struct Actor *self, struct EventScene *scene);
void SeraFirstForm_SpawnTimedSpark(struct Actor *self, struct EventScene *scene);
void SeraFirstForm_SpawnSmallEntityRing(struct Actor *self, struct EventScene *scene);
void SeraFirstForm_SpawnSparkRingsPeriodically(struct Actor *self, struct EventScene *scene);
uint32_t SeraFirstForm_Variant2_FadeOutParts(struct Actor *self, SeraFirstFormData *data);
#endif
