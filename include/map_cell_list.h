#ifndef MML2_MAP_CELL_LIST_H
#define MML2_MAP_CELL_LIST_H

#include "scalar_types.h"

struct MapCell;

/* A cell's offset from the tested point, around 0x8000 in x and z. */
typedef struct CollisionCellOffset {
    short x, z;
} CollisionCellOffset;

/* A listed cell's position, as one word or as its x and z halves. */
typedef union CollisionCellPosition {
    uint32_t word;
    struct {
        short x, z;
    } corner;
} CollisionCellPosition;

/* The collision test's cell list (collision_test.h), which ListMapCellsAroundPoint and its callers reach from the start
   of fast memory. */
typedef struct MapCellWork {
    uint8_t _00[0xf4];
    uint32_t collisionCells[4]; /* kept in g_fastMemoryPointers */
    uint8_t _104[0xc];
    CollisionCellOffset offsets[4];
    CollisionCellPosition points[4];
} MapCellWork;

#define g_collisionCellOffsets (((MapCellWork *)FAST_MEMORY(0x1F800000))->offsets)
#define g_collisionCellList ((struct MapCell **)FAST_MEMORY_POINTER(0x1F8000F4))
#define g_collisionCellPoints (((MapCellWork *)FAST_MEMORY(0x1F800000))->points)

int ListMapCellsAroundPoint(short *point);

#endif
