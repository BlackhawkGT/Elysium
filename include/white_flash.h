#ifndef MML2_WHITE_FLASH_H
#define MML2_WHITE_FLASH_H

#include "entity.h"
#include "libgte.h"
#include "libgpu.h"
#include "screen_fade_tasks.h"

typedef SVECTOR FlashFinishPoint;
typedef VECTOR FlashFinishPosition;

extern uint8_t g_ringSpikeLengthShifts[16];

void WhiteFlash_DrawSpikedRing(SmallEntity *self);
void WhiteFlash_DrawFadingRing(SmallEntity *self);

#endif
