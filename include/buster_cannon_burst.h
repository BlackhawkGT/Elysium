#ifndef MML2_BUSTER_CANNON_BURST_H
#define MML2_BUSTER_CANNON_BURST_H

#include "entity.h"

void BusterCannonBurst_DrawFlare(Model *self, signed char *sparks);
void BusterCannonBurst_DrawFadingFlare(Model *self, signed char *sparks);
void DrawBusterCannonBurst(Model *self, signed char *sparks, int radius);

#endif
