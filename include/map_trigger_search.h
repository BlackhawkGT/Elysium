#ifndef MML2_MAP_TRIGGER_SEARCH_H
#define MML2_MAP_TRIGGER_SEARCH_H

#include "entity.h"
#include "libgte.h"
#include "collision_cell_tests.h"
#include "map_collision_work.h"
#include "map_cell_list.h"
#include "game_globals.h"

typedef union TriggerMatrix {
    MATRIX matrix;
    uint32_t d[8];
} TriggerMatrix;

#endif
