#ifndef MML2_AFTER_FORBIDDEN_PROPS_FUNCTIONS_H
#define MML2_AFTER_FORBIDDEN_PROPS_FUNCTIONS_H

struct Model;

void AfterForbiddenIslandProps_SpawnSparkles(struct Model *self);
void SpawnTravelingPulseGlow(struct Model *self);
void StartDialogueWhenExamined(struct Model *self, unsigned short message);

#endif
