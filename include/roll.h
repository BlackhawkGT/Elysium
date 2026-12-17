#ifndef MML2_ROLL_H
#define MML2_ROLL_H

#include "event_scene.h"
#include "scalar_types.h"
#include "hit_record.h"

typedef struct RollNinoRoofData {
    struct Actor *roof; /* the actor she works on */
    uint8_t status;
    uint8_t repeatsLeft;
    uint8_t toolInHand;
    uint8_t _07[0x19];
} RollNinoRoofData;

#define ROLL_NINO_ROOF_DATA(e) ((RollNinoRoofData *)&(e)->data)

typedef struct RollTundraData {
    HitRecord hit;
    int16_t hitHeading;
    uint8_t _0A[6];
    union {
        int16_t fallHeading;
        int16_t timer;
    } fallHeadingData;
    int16_t playerX;
    int16_t playerZ;
    int16_t targetX;
    int16_t targetZ;
    uint8_t sight;
    uint8_t contact;
    signed char behavior;
    signed char wallCooldown;
    uint8_t hitsLeft;
    signed char animationFrame;
} RollTundraData;

#define ROLL_BOUNCES 0x40

#define ROLL_IGNORES_WALLS 0x08

#define ROLL_TUNDRA_DATA(e) ((RollTundraData *)&(e)->data)

typedef struct RollData {
    HitRecord hit;
    uint8_t _08[0x0A];
    uint8_t unusedTalkingByte;
    uint8_t _13;
    uint8_t behavior;
    uint8_t lookMode;
    signed char lookHoldTimer;
    uint8_t contact;
    uint8_t _18[8];
} RollData;

typedef struct RollPathPoint {
    int16_t x;
    int16_t command;
    int16_t z;
    int16_t heading;
} RollPathPoint;

typedef struct RollTalkerData {
    FaceMotion face;
    uint8_t behavior;
    uint8_t lookMode;
    uint8_t animationFrame;
    uint8_t pose;
    uint8_t pathPoint;
    uint8_t _15[0x0B];
} RollTalkerData;

#define ROLL_TALKER_DATA(e) ((RollTalkerData *)&(e)->data)

#endif
