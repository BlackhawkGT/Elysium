#ifndef MML2_WORLD_MAP_CURSOR_H
#define MML2_WORLD_MAP_CURSOR_H

#include "entity.h"
#include "state_tables.h"

extern ModelFunc g_worldMapCursorVariants[];

void UpdateWorldMapCursor(Model *self);
void WorldMapCursor_UpdateCursorOrFollower(Model *self);
void WorldMapCursor_UpdateCursor(Model *self);
void WorldMapCursor_FollowCursor(Model *self);
void WorldMapCursor_UpdateLinkedIcon(Model *self);
void WorldMapCursor_FollowLinkedIcon(Model *self);

#endif
