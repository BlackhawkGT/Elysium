#ifndef MML2_CANNON_FISH_SNOWLBIT_H
#define MML2_CANNON_FISH_SNOWLBIT_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct MachineGunCannonData {
    HitRecord hit;
    int16_t barrelPitch;
    int16_t turretTurn;
    int16_t shotRoll;
    uint8_t _0E[2];
    int16_t damageTaken;
    signed char animationLooped;
    uint8_t smokeTimer;
    signed char frameCount;
    signed char timer;
    signed char shotTimer;
    signed char shotCount;
    uint8_t _18[8];
} MachineGunCannonData;

typedef struct NinoRuinsFishData {
    HitRecord hit;
    int16_t timer;
    int16_t dieAfterStun;
    int16_t surfaceY;
    uint16_t targetLink;
    uint8_t contact;
    uint8_t status;
    uint8_t animationStartFrame;
    uint8_t _13[0xd];
} NinoRuinsFishData;

#define NINO_RUINS_FISH_DATA(e) ((NinoRuinsFishData *)&(e)->data)

typedef struct SnowlbitData {
    HitRecord hit;
    int32_t playerDistance;
    uint32_t hitShape;
    int16_t turnStep;
    uint8_t _12[2];
    uint8_t status;
    uint8_t contact;
    signed char timer;
    signed char turnSign;
    uint8_t hopCount;
    uint8_t _19[7];
} SnowlbitData;

#define SNOWLBIT_DATA(e) ((SnowlbitData *)&(e)->data)

struct EntityBody;

typedef struct SnowlbitShotData {
    struct EntityBody *parent;
    HitRecord hit;
    int16_t size;
    uint16_t timer;
    uint8_t _10;
    uint8_t frame;
    uint8_t _12[14];
} SnowlbitShotData;

#define SNOWLBIT_SHOT_DATA(e) ((SnowlbitShotData *)&(e)->data)

#endif
