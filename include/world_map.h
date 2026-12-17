#ifndef MML2_WORLD_MAP_H
#define MML2_WORLD_MAP_H

#include "entity.h"
#include "scalar_types.h"
#include "world_map_positions.h"

typedef struct WorldMapScene {
    struct EntityBody *cursor;
    struct EntityBody *linkedIcon;
    uint8_t introDone;
    uint8_t introTime;
    uint8_t idleTime;
    uint8_t hintHidden;
    uint8_t locationSet;
    uint8_t highlighted;
    uint8_t location;
    uint8_t inputReady;
    uint8_t leaveFade;
    uint8_t _11[15];
    WorldMapPosition cursorPosition;
    uint8_t _2C[4];
    WorldMapPosition linkedPosition;
} WorldMapScene;

#endif
