#ifndef MML2_RISING_SMOKE_PUFFS_H
#define MML2_RISING_SMOKE_PUFFS_H

#include "game_macros.h"
#include "rising_smoke_puff_work.h"

#define RISING_SMOKE_PUFF_WORK(e) (&((RisingSmokePuffModel *)(e))->smoke.work)

extern uint8_t g_risingSmokePuffsFrameColumns[8];

#endif
