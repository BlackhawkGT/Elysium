#ifndef MML2_HOVER_GUSTAFF_CALLS_H
#define MML2_HOVER_GUSTAFF_CALLS_H

#include "scalar_types.h"

struct Actor;

void AimHoverGustaffPartAtPlayer(struct Actor *self, short *localPoint, int part, int aimMode);
void HoverGustaff_SetHitSpheres(struct Actor *self);
void HoverGustaff_SpawnServbotGroup(struct Actor *self);
void HoverGustaff_SpawnLockOn(struct Actor *self, uint32_t variant);

void HoverGustaff_FireFlameSpray(struct Actor *self, short pitchChange, short headingChange, uint8_t shotSetting);

#endif
