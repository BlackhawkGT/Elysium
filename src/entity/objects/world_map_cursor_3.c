#include "world_map_cursor.h"

/* 0x800E7338 */
void WorldMapCursor_UpdateCursorOrFollower(Model *self)
{
    if (*(signed char *)&self->spawn.settings.spawnSetting4 == 0) {
        WorldMapCursor_UpdateCursor(self);
        return;
    }
    WorldMapCursor_FollowCursor(self);
}

/* 0x800E77C4 */
void WorldMapCursor_UpdateLinkedIconOrFollower(Model *self)
{
    if (*(signed char *)&self->spawn.settings.spawnSetting4 == 0) {
        WorldMapCursor_UpdateLinkedIcon(self);
        return;
    }
    WorldMapCursor_FollowLinkedIcon(self);
}
