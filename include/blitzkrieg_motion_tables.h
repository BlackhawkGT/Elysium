#ifndef MML2_BLITZKRIEG_MOTION_TABLES_H
#define MML2_BLITZKRIEG_MOTION_TABLES_H

#include "scalar_types.h"
#include "player_struct.h"
#include "struct_copies.h"

extern int32_t g_blitzkriegSideDistance;
extern uint8_t g_blitzkriegRandomFlagTable[8];
extern int32_t g_blitzkriegChainParts[4];

#define g_blitzkriegHitPoints ((PartPosition *)FAST_MEMORY(0x1F800120))

#endif
