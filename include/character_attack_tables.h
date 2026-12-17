#ifndef MML2_CHARACTER_ATTACK_TABLES_H
#define MML2_CHARACTER_ATTACK_TABLES_H

#include "scalar_types.h"
#include "struct_copies.h"
#include "cell_area.h"

extern uint16_t g_servbotThrowCries[4];
extern int16_t g_servbotBombMissDistances[4];
extern int32_t g_servbotThrowSounds[4];
extern PaddedShortVector g_servbotPerchSpots[2];
extern uint16_t g_klaymoorAimSounds[2];
extern CellArea g_wojigaironArenaCells[];
EntityPosition PickPointForPlayerArea(void);

#define WOJIGAIRON_LIFE_RAN_OUT 0x4

#endif
