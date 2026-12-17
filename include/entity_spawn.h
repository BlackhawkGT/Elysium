#ifndef MML2_ENTITY_SPAWN_H
#define MML2_ENTITY_SPAWN_H

#include "scalar_types.h"

/* Values of EntitySpawn.pool, the pool the entity comes from. */
#define SPAWN_PLAYER 0x00
#define SPAWN_ACTOR 0x20
#define SPAWN_OBJECT 0x40
#define SPAWN_MODEL 0x60
#define SPAWN_COMMON_MODEL 0x61
#define SPAWN_UNIT 0xA0
#define SPAWN_COMMON_UNIT 0xA1
#define SPAWN_SMALL 0xE0

typedef struct EntitySpawn {
    uint8_t flags;
    uint8_t slot;
    uint8_t pool;
    uint8_t spawnFlags;
    uint8_t type;
    uint8_t subtype;
    uint8_t variant;
    uint8_t statsRow;
    uint8_t settings[4];
    int16_t x;
    int16_t y;
    int16_t z;
    uint16_t heading;
} EntitySpawn;

typedef struct FlaggedEntitySpawn {
    uint8_t flags;
    uint8_t slot;
    uint8_t pool;
    uint8_t spawnFlags;
    uint8_t type;
    uint8_t subtype;
    uint8_t variant;
    uint8_t statsRow;
    uint8_t settings[4];
    int16_t x;
    int16_t y;
    int16_t z;
    uint16_t heading;
    uint32_t stageFlag;
} FlaggedEntitySpawn;

/* This value of EntitySpawn.flags ends an area's list. */
#define SPAWN_LIST_END 0xFF

#endif
