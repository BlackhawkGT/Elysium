#ifndef MML2_ENTITY_CELL_MARKS_H
#define MML2_ENTITY_CELL_MARKS_H

#include "entity.h"
#include "game_globals.h"
#include "collision_links.h"

/* The cell-mark list has the same fixed address in both versions. */
#define g_entityCellMarks ((uint32_t *)FILE_MEMORY(0x801AE700))

extern uint32_t g_usedEntityCellMarks;

#endif
