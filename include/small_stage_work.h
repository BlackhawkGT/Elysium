#ifndef MML2_SMALL_STAGE_WORK_H
#define MML2_SMALL_STAGE_WORK_H

#include "entity.h"
#include "game_macros.h"

typedef struct WatchedMapPieceWork {
    int16_t life[7];
} WatchedMapPieceWork;

/* The 7 life values are stored over the SmallEntity's position and data. */
#define WATCHED_MAP_PIECE_WORK(e) ((WatchedMapPieceWork *)((uint8_t *)(e) + offsetof(SmallEntity, position)))

extern uint8_t g_watchedMapPieceCells[13][2];
void InitMapPieceLifeWatch(SmallEntity *spawner);

#endif
