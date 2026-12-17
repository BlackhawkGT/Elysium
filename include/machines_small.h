#ifndef MML2_MACHINES_SMALL_H
#define MML2_MACHINES_SMALL_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct KalmareData {
    HitRecord hit;
    uint16_t countdown;
    uint16_t timer;
    union {
        int16_t tickTimer;
        uint8_t tickTimerLow;
    } tickTimerData;
    uint8_t hoverAngle;
    signed char blinkTimer;
    uint8_t _10[0x10];
} KalmareData;

typedef struct AirshipData {
    HitRecord hit;
    uint8_t _08[8];
    uint8_t emitStage;
    uint8_t hitCooldown;
    uint8_t damageStageRaised;
    uint8_t playerHitOnce;
    uint8_t _14[0xc];
} AirshipData;
typedef struct AmistalData {
    HitRecord hit;
    uint8_t _08[8];
    union {
        int16_t deathTimer;
        uint8_t deathTimerLow;
    } deathTimerData;
    uint8_t _12[2];
    int16_t spawnTimer;
    uint8_t _16;
    uint8_t status;
    uint8_t _18[8];
} AmistalData;
typedef struct BlitzkriegActorData {
    struct BlitzkriegData *shared;
    uint8_t _04[2];
    uint8_t holdAnimationFrame;
    uint8_t _07[0x19];
} BlitzkriegActorData;
#define AIRSHIP_DATA(e) ((AirshipData *)&(e)->data)
#define AMISTAL_DATA(e) ((AmistalData *)&(e)->data)
#define BLITZKRIEG_ACTOR_DATA(e) ((BlitzkriegActorData *)&(e)->data)
#define KALMARE_DATA(e) ((KalmareData *)&(e)->data)

typedef struct RecoillessBatteryData {
    HitRecord hit;
    uint8_t _08[8];
    int16_t gunTurn;
    int16_t aimHeight;
    uint8_t timer;
    uint8_t _15[0xb];
} RecoillessBatteryData;

typedef struct ShoebafunData {
    HitRecord hit;
    int16_t timer;
    int16_t mashesLeft;
    uint8_t _0C[0x14];
} ShoebafunData;

#define RECOILLESS_BATTERY_DATA(e) ((RecoillessBatteryData *)&(e)->data)
#define SHOEBAFUN_DATA(e) ((ShoebafunData *)&(e)->data)

#endif
