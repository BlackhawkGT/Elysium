#ifndef MML2_HOVER_GUSTAFF_STATE_CALLS_H
#define MML2_HOVER_GUSTAFF_STATE_CALLS_H
#include "scalar_types.h"
struct Actor;
uint32_t HoverGustaff_TakeDamage(struct Actor *self);
uint32_t HoverGustaff_MoveWithMapCollision(struct Actor *self);
extern void (*g_hoverGustaffSteps[])(struct Actor *self);
extern void (*g_hoverGustaffSaulKadaRuinsBVariant1States[])(struct Actor *self);
void HoverGustaff_FireGunShot(struct Actor *self, int gun);

uint8_t HoverGustaff_PickTarget(struct Actor *self);
signed char HoverGustaff_ApproachTarget(struct Actor *self);

#endif
