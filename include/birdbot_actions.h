#ifndef MML2_BIRDBOT_ACTIONS_H
#define MML2_BIRDBOT_ACTIONS_H

#include "scalar_types.h"

struct Actor;
struct BirdbotData;

extern uint16_t g_birdbotPilotBlinkParts[];

void Birdbot_StartAttackForRange(struct Actor *self, int inRange);
void BirdbotPilot_TogglePartPair(struct Actor *self, struct BirdbotData *data);
void ToggleBirdbotPartPair(struct Actor *self, struct BirdbotData *data);
int PlaceNextToParentModel(struct Actor *self, unsigned int reach, int angle);

#endif
