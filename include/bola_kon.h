#ifndef MML2_BOLA_KON_H
#define MML2_BOLA_KON_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct BolaData {
    union {
        HitRecord hit;
        struct {
            uint8_t pad[4];
            signed char partLevel;
        } level;
    } hitData;
    HitRecord armHit;
    union {
        int16_t rollSpeed;
        uint16_t animationStart;
        struct {
            uint8_t _10;
            uint8_t sceneAnimationFrame;
        } animation;
    } rollSpeedData;
    uint8_t status;
    uint8_t volleysInARow;
    uint8_t contact;
    uint8_t isBoss;
    signed char brightness;
    uint8_t soundTimer;
    int16_t damageTaken;
    uint8_t bobMode;
    signed char areaSignal;
    signed char hitCooldown;
    union {
        uint8_t ringCount;
        uint8_t signalWait;
        uint8_t volleysLeft;
        uint8_t pauseTimer;
    } ringCountData;
    int16_t waitTimer;
} BolaData;

typedef struct SnowRabbitData {
    HitRecord hit;
    int16_t hitHeading;
    uint8_t _0A[6];
    int16_t timer;
    int16_t turnStep;
    int16_t targetHeading;
    uint8_t contact;
    uint8_t status;
    uint8_t _18[8];
} SnowRabbitData;

#define BOLA_DATA(e) ((BolaData *)&(e)->data)
#define SNOW_RABBIT_DATA(e) ((SnowRabbitData *)&(e)->data)

/* BolaData.status bits. */
#define BOLA_BOUNCES 0x01
/* It stops steering toward its target and levels its tilt. */
#define BOLA_NO_STEERING 0x02
/* No body capsule, shadow or damage. */
#define BOLA_NO_HIT_SHAPES 0x04
#define BOLA_ARMORED 0x08
/* The head stops aiming at the player and turns level. */
#define BOLA_NO_AIMING 0x10
#define BOLA_ARM_ATTACK 0x20
#define BOLA_NO_LOCK_ON 0x40
/* Its body only registers touches and it takes no damage, as while it vanishes. */
#define BOLA_HARMLESS 0x80

typedef struct BolaSceneData {
    uint8_t cue;
    uint8_t _01;
    int16_t ringCount;
    uint8_t _04[0xc];
    union {
        int16_t brightness;
        uint8_t stageCue;
    } brightnessData;
    int16_t stageRingCount;
    uint8_t animationFlags;
    uint8_t animationFrame;
    uint8_t _16[0xa];
} BolaSceneData;
#define BOLA_SCENE_DATA(e) ((BolaSceneData *)&(e)->data)

#endif
