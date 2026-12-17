#include "state_tables.h"
#include "world_map_cursor.h"

void WorldMapCursor_UpdateLinkedIconOrFollower(Model *self);

/* 0x800E9250 */
ModelFunc g_worldMapCursorVariants[] = {
    WorldMapCursor_UpdateCursorOrFollower,
    WorldMapCursor_UpdateLinkedIconOrFollower,
};
