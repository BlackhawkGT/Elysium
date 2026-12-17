#ifndef MML2_DRACHE_SHIPS_H
#define MML2_DRACHE_SHIPS_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct BonneDracheData {
    union {
        HitRecord collision;
        struct {
            int16_t baseHeight;
            int16_t topHeight;
            uint16_t bobPhase;
            int16_t countdown;
        } hover;
    } work;
    union {
        struct {
            uint8_t status;
            uint8_t moveFlags;
        } bytes;
        int16_t heading;
    } statusData;
    signed char climb;
    signed char legTimer;
    uint8_t flags;
    uint8_t counter;
    signed char timer;
    uint8_t _0F;
} BonneDracheData;

typedef struct GlydeDracheData {
    HitRecord hit;
    uint8_t status;
    uint8_t moveFlags;
    uint8_t wallHits;
    signed char climb;
    uint8_t legTimer;
    uint8_t fireTimer;
    union {
        uint16_t waitTimer;
        struct {
            uint8_t turnLimit;
            uint8_t countdown;
        } turning;
    } waitTimerData;
} GlydeDracheData;

#define BONNE_DRACHE_DATA(e) ((BonneDracheData *)&(e)->data)

/* BonneDracheData.statusData.bytes.status bits. */
#define BONNE_DRACHE_NO_BANKING 0x08
#define BONNE_DRACHE_ROTATE_AROUND_PIVOT 0x10
#define BONNE_DRACHE_LOOK_AHEAD 0x20
/* Keeps the map cell of a blocked spot ahead in the spawn settings. */
#define BONNE_DRACHE_SAVE_BLOCKED_SPOT 0x40
#define BONNE_DRACHE_NO_LOCK_ON 0x80

/* BonneDracheData.statusData.bytes.moveFlags: the line test started off the map. */
#define BONNE_DRACHE_OFF_MAP 0x10

/* BonneDracheData.flags bits. */
#define BONNE_DRACHE_PENDULUM_SWING 0x10
#define BONNE_DRACHE_NO_WALL_COLLISION 0x20

#define DRACHE_FLASH_HIT_MASK 0x007F0000

#define GLYDE_DRACHE_DATA(e) ((GlydeDracheData *)&(e)->data)

/* GlydeDracheData.status bits. */
#define GLYDE_DRACHE_NO_BANKING 0x08
#define GLYDE_DRACHE_ROTATE_AROUND_PIVOT 0x10
/* Also tests the map on both sides of the ship. */
#define GLYDE_DRACHE_CHECK_SIDES 0x20
#define GLYDE_DRACHE_NO_LOCK_ON 0x40
#define GLYDE_DRACHE_NO_MAP_COLLISION 0x80

/* GlydeDracheData.moveFlags bits. */
#define GLYDE_DRACHE_PENDULUM_SWING 0x10
#define GLYDE_DRACHE_NO_WALL_COLLISION 0x20

typedef struct BonneDracheSceneData {
    union {
        int32_t targetY;
        struct {
            uint16_t _00;
            int16_t targetYUnits;
        } units;
    } targetYData;
    int32_t startY;
    union {
        int16_t frame;
        uint8_t frameLow;
    } frameData;
    int16_t frameCount;
    uint8_t _0C[4];
} BonneDracheSceneData;

#define BONNE_DRACHE_SCENE_DATA(e) ((BonneDracheSceneData *)&(e)->data)

#endif
